"""Parse the audited IAS physics source for the offline C++ port."""

import argparse
from dataclasses import dataclass
from pathlib import Path
import re


@dataclass(frozen=True)
class Node:
    kind: str
    args: tuple
    line: int

    def __iter__(self):
        return iter((self.kind, *self.args))

    def __getitem__(self, index):
        return (self.kind, *self.args)[index]


@dataclass(frozen=True)
class Token:
    kind: str
    text: str
    line: int


class SyntaxError(ValueError):
    pass


_KEYWORDS = set(
    "and break do else elseif end false for function goto if in local nil not "
    "or repeat return then true until while".split()
)
_LONG_OPEN = re.compile(r"\[(=*)\[")
_LEX = re.compile(
    r"(?P<space>\s+)"
    r"|(?P<number>0[xX][\da-fA-F]+(?:\.[\da-fA-F]*)?(?:[pP][+-]?\d+)?"
    r"|(?:\d+(?:\.(?!\.)\d*)?|\.\d+)(?:[eE][+-]?\d+)?)"
    r"|(?P<name>[A-Za-z_]\w*)"
    r"""|(?P<string>"(?:[^"\\\n]|\\.)*"|'(?:[^'\\\n]|\\.)*')"""
    r"|(?P<symbol>\.\.\.|\.\.|[~=<>]=|//|<<|>>|::|[+*/%^#<>=&|~.,;:(){}\[\]-])",
    re.ASCII,
)
_ESCAPES = {
    "a": "\a", "b": "\b", "f": "\f", "n": "\n", "r": "\r", "t": "\t", "v": "\v",
    "\\": "\\", "'": "'", '"': '"',
}
_STRING_ESCAPE = re.compile(r"\\(x[\da-fA-F]{2}|\d{1,3}|.)")


def _decode_string(text, line):
    def decode(match):
        escape = match[1]
        if escape in _ESCAPES:
            return _ESCAPES[escape]
        if escape.startswith("x") and len(escape) == 3:
            return chr(int(escape[1:], 16))
        if escape.isdecimal() and int(escape) <= 255:
            return chr(int(escape))
        raise SyntaxError(f"line {line}: unsupported string escape {match[0]!r}")

    return _STRING_ESCAPE.sub(decode, text[1:-1])


def _tokens(source):
    position = 0
    line = 1
    while position < len(source):
        comment = source.startswith("--", position)
        opening = _LONG_OPEN.match(source, position + 2 if comment else position)
        if opening:
            closing = "]" + opening[1] + "]"
            end = source.find(closing, opening.end())
            if end < 0:
                raise SyntaxError(f"line {line}: unterminated long comment or string")
            text = source[opening.end():end]
            if not comment:
                yield Token("string", text.removeprefix("\n"), line)
            end += len(closing)
        elif comment:
            newline = source.find("\n", position)
            end = len(source) if newline == -1 else newline
        else:
            match = _LEX.match(source, position)
            if not match:
                raise SyntaxError(f"line {line}: unexpected character {source[position]!r}")
            kind = match.lastgroup
            text = match[0]
            end = match.end()
            if kind == "name" and text in _KEYWORDS or kind == "symbol":
                kind = text
            if kind == "string":
                text = _decode_string(text, line)
            if kind != "space":
                yield Token(kind, text, line)
        line += source.count("\n", position, end)
        position = end
    yield Token("eof", "", line)


# Right binding powers are one greater than left binding powers for
# left-associative operators. Exponentiation binds more tightly than unary.
_PRECEDENCE = {
    "or": (1, 2), "and": (2, 3),
    "<": (3, 4), ">": (3, 4), "<=": (3, 4), ">=": (3, 4), "~=": (3, 4), "==": (3, 4),
    "|": (4, 5), "~": (5, 6), "&": (6, 7), "<<": (7, 8), ">>": (7, 8),
    "..": (8, 8), "+": (9, 10), "-": (9, 10),
    "*": (10, 11), "/": (10, 11), "//": (10, 11), "%": (10, 11),
    "^": (12, 12),
}
_UNARY = {"not", "#", "-", "~"}
_BLOCK_END = {"end", "else", "elseif", "until", "eof"}
_LVALUE = {"name", "index"}


class Parser:
    def __init__(self, source):
        self.tokens = iter(_tokens(source))
        self.current = next(self.tokens)
        self.following = next(self.tokens, self.current)

    def take(self):
        token = self.current
        self.current = self.following
        self.following = next(self.tokens, self.current)
        return token

    def accept(self, kind):
        if self.current.kind == kind:
            return self.take()
        return None

    def expect(self, kind):
        token = self.accept(kind)
        if token is None:
            self.error(f"expected {kind!r}")
        return token

    def error(self, explanation):
        token = self.current
        raise SyntaxError(f"line {token.line}: {explanation}, got {token.text or token.kind!r}")

    def list_of(self, parse_item):
        entries = [parse_item()]
        while self.accept(","):
            entries.append(parse_item())
        return entries

    def name(self):
        return self.expect("name").text

    def block(self):
        statements = []
        while self.current.kind not in _BLOCK_END:
            if self.accept(";"):
                continue
            item = self.statement()
            statements.append(item)
            if item.kind == "return":
                self.accept(";")
                if self.current.kind not in _BLOCK_END:
                    self.error("expected a block terminator after return")
        return statements

    def statement(self):
        token = self.current
        kind = token.kind
        line = token.line
        if self.accept("local"):
            if self.accept("function"):
                name = self.name()
                return Node("localfunc", (name, self.function(line)), line)
            names = self.list_of(self.name)
            values = self.list_of(self.expression) if self.accept("=") else []
            return Node("local", (names, values), line)
        if self.accept("function"):
            target = Node("name", (self.name(),), line)
            while dot := self.accept("."):
                target = self.member(target, dot.line)
            method = self.accept(":")
            if method:
                target = self.member(target, method.line)
            value = self.function(line, bool(method))
            return Node("assign", ([target], [value]), line)
        if self.accept("return"):
            values = [] if self.current.kind in _BLOCK_END | {";"} else self.list_of(self.expression)
            return Node("return", (values,), line)
        if self.accept("break"):
            return Node("break", (), line)
        if self.accept("do"):
            body = self.block()
            self.expect("end")
            return Node("do", (body,), line)
        if self.accept("while"):
            condition = self.expression()
            self.expect("do")
            body = self.block()
            self.expect("end")
            return Node("while", (condition, body), line)
        if self.accept("repeat"):
            body = self.block()
            self.expect("until")
            return Node("repeat", (body, self.expression()), line)
        if self.accept("if"):
            branches = [self.if_branch()]
            while self.accept("elseif"):
                branches.append(self.if_branch())
            otherwise = self.block() if self.accept("else") else None
            self.expect("end")
            return Node("if", (branches, otherwise), line)
        if self.accept("for"):
            name = self.name()
            if self.accept("="):
                begin = self.expression()
                self.expect(",")
                end = self.expression()
                step = self.expression() if self.accept(",") else None
                self.expect("do")
                body = self.block()
                self.expect("end")
                return Node("fornum", (name, begin, end, step, body), line)
            names = [name, *self.list_of(self.name)] if self.accept(",") else [name]
            self.expect("in")
            values = self.list_of(self.expression)
            self.expect("do")
            body = self.block()
            self.expect("end")
            return Node("forin", (names, values, body), line)
        if kind not in {"name", "("}:
            self.error("expected a statement")
        first = self.prefix()
        if first.kind == "call" and self.current.kind not in {"=", ","}:
            return Node("callstmt", (first,), line)
        targets = [first, *self.list_of(self.prefix)] if self.accept(",") else [first]
        if any(target.kind not in _LVALUE for target in targets):
            self.error("assignment target must be a variable or table field")
        self.expect("=")
        return Node("assign", (targets, self.list_of(self.expression)), line)

    def if_branch(self):
        condition = self.expression()
        self.expect("then")
        return condition, self.block()

    def function(self, line, method=False):
        self.expect("(")
        parameters = self.list_of(self.name) if self.current.kind != ")" else []
        if method:
            parameters.insert(0, "self")
        self.expect(")")
        body = self.block()
        self.expect("end")
        return Node("function", (parameters, body), line)

    def expression(self, minimum=1):
        token = self.current
        kind = token.kind
        line = token.line
        if kind in _UNARY:
            self.take()
            left = Node("unary", (kind, self.expression(11)), line)
        elif kind in {"name", "("}:
            left = self.prefix()
        elif kind in {"number", "string"}:
            self.take()
            left = Node(kind, (token.text,), line)
        elif kind == "nil":
            self.take()
            left = Node("nil", (), line)
        elif kind in {"true", "false"}:
            self.take()
            left = Node("bool", (kind == "true",), line)
        elif self.accept("function"):
            left = self.function(line)
        elif kind == "{":
            left = self.table()
        else:
            self.error("expected an expression")
        while powers := _PRECEDENCE.get(self.current.kind):
            left_power, right_power = powers
            if left_power < minimum:
                break
            operator = self.take()
            right = self.expression(right_power)
            left = Node("binary", (operator.kind, left, right), operator.line)
        return left

    def member(self, target, line):
        return Node("index", (target, Node("string", (self.name(),), line)), line)

    def prefix(self):
        token = self.take()
        if token.kind == "(":
            result = Node("group", (self.expression(),), token.line)
            self.expect(")")
        elif token.kind == "name":
            result = Node("name", (token.text,), token.line)
        else:
            raise SyntaxError(f"line {token.line}: expected a prefix expression, got {token.text!r}")
        while True:
            line = self.current.line
            if self.accept("["):
                key = self.expression()
                self.expect("]")
                result = Node("index", (result, key), line)
            elif self.accept("."):
                result = self.member(result, line)
            elif self.current.kind in {"(", "{", "string"}:
                result = Node("call", (result, self.arguments()), line)
            else:
                return result

    def arguments(self):
        if self.accept("("):
            arguments = self.list_of(self.expression) if self.current.kind != ")" else []
            self.expect(")")
            return arguments
        if self.current.kind == "{":
            return [self.table()]
        token = self.expect("string")
        return [Node("string", (token.text,), token.line)]

    def table(self):
        brace = self.expect("{")
        fields = []
        while self.current.kind != "}":
            if self.accept("["):
                key = self.expression()
                self.expect("]")
                self.expect("=")
            elif self.current.kind == "name" and self.following.kind == "=":
                token = self.take()
                key = Node("string", (token.text,), token.line)
                self.expect("=")
            else:
                key = None
            fields.append((key, self.expression()))
            if not self.accept(",") and not self.accept(";"):
                break
        self.expect("}")
        return Node("table", (fields,), brace.line)


def parse(source):
    parser = Parser(source)
    result = parser.block()
    parser.expect("eof")
    return result


if __name__ == "__main__":
    arguments = argparse.ArgumentParser(description=__doc__)
    arguments.add_argument("source", type=Path)
    source_path = arguments.parse_args().source
    try:
        statements = parse(source_path.read_text(encoding="utf-8"))
    except SyntaxError as error:
        arguments.exit(1, f"{source_path}:{error}\n")
    print(f"{source_path}: parsed {len(statements)} top-level statements")
