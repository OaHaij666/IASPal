"""Compile the fixed IAS secondary-motion reference to C++ statements.

Only the syntax exercised by the audited solver is lowered. The result contains
native function bodies and native control flow, with shared cells preserving
mutable captures. This tool runs offline when regenerating the checked-in port.
"""

import argparse
from dataclasses import dataclass, field
import re
from pathlib import Path

from parse import parse


@dataclass(eq=False)
class Function:
    name: str
    node: object
    parent: object = None
    captures: dict = field(default_factory=dict)
    params: list = field(default_factory=list)
    direct_calls: dict = field(default_factory=dict)


@dataclass(eq=False)
class Binding:
    name: str
    owner: Function
    captured: bool = False
    assigned: bool = False
    materialized: bool = False
    initial: object = None

    def get(self):
        return f"{self.name}->value" if self.captured else self.name


class Analysis:
    def __init__(self, program):
        self.functions = [Function("loadSolver", None)]
        self.current = self.functions[0]
        self.bindings = {}
        self.declarations = {}
        self.closures = {}
        self.scope = {}
        self.serial = 0
        self.uses = []
        self.calls = {}
        self.block(program)
        self.resolve_captures()

    def bind(self, name, initial=None):
        self.serial += 1
        binding = Binding(f"{name}_{self.serial}", self.current, initial=initial)
        self.scope[name] = binding
        return binding

    def use(self, node, assign=False, callee=False):
        name = node[1]
        binding = self.scope.get(name)
        self.bindings[id(node)] = binding
        if binding is None:
            return
        if assign:
            binding.assigned = True
        self.uses.append((self.current, node, binding, callee))

    def capture(self, function, binding):
        changed = False
        while function is not binding.owner:
            binding.captured = True
            if binding not in function.captures:
                changed = True
                function.captures[binding] = None
            function = function.parent
        return changed

    def resolve_captures(self):
        for owner, node, binding, callee in self.uses:
            initial = binding.initial
            if callee and not binding.assigned and initial and initial.kind == "function":
                target = self.closures[id(initial)]
                self.calls[id(node)] = target
                owner.direct_calls[target] = None
            else:
                binding.materialized = True
                self.capture(owner, binding)
        changed = True
        while changed:
            changed = False
            for caller in self.functions:
                for callee in caller.direct_calls:
                    for binding in tuple(callee.captures):
                        changed |= self.capture(caller, binding)

    def block(self, statements, scoped=False):
        previous = self.scope
        if scoped:
            self.scope = previous.copy()
        for statement in statements:
            self.statement(statement)
        self.scope = previous

    def function(self, node, name):
        number = len(self.functions)
        # A source identifier can be a C++ keyword but the suffix makes the
        # emitted symbol unambiguous. Named functions ease native profiling.
        function = Function(f"{name}_{node.line}_{number}", node, self.current)
        self.functions.append(function)
        self.closures[id(node)] = function
        saved_function, saved_scope = self.current, self.scope
        self.current, self.scope = function, self.scope.copy()
        function.params = [self.bind(param) for param in node[1]]
        self.block(node[2])
        self.current, self.scope = saved_function, saved_scope

    def expression(self, node, hint=None):
        match tuple(node):
            case ("name", _):
                self.use(node)
            case ("index", target, key):
                self.expression(target)
                self.expression(key)
            case ("call", callee, args):
                if callee.kind == "name":
                    self.use(callee, callee=True)
                else:
                    self.expression(callee)
                for arg in args:
                    self.expression(arg)
            case ("function", _, _):
                self.function(node, hint or "closure")
            case ("table", entries):
                for key, value in entries:
                    if key is not None:
                        self.expression(key)
                    self.expression(value, key[1] if key is not None and key.kind == "string" else None)
            case ("binary", _, left, right):
                self.expression(left)
                self.expression(right)
            case ("unary", _, expr) | ("group", expr):
                self.expression(expr)
            case ("nil",) | ("bool" | "string" | "number", _):
                pass
            case _:
                raise ValueError(f"line {node.line}: unrecognized expression {node.kind}")

    def statement(self, node):
        match tuple(node):
            case ("local", names, values):
                for i, value in enumerate(values):
                    self.expression(value, names[i] if i < len(names) else None)
                self.declarations[id(node)] = [
                    self.bind(name, values[i] if i < len(values) else None)
                    for i, name in enumerate(names)
                ]
            case ("localfunc", name, value):
                self.declarations[id(node)] = [self.bind(name, value)]
                self.expression(value, name)
            case ("assign", targets, values):
                for target in targets:
                    if target.kind == "name":
                        self.use(target, assign=True)
                    else:
                        self.expression(target)
                for i, value in enumerate(values):
                    hint = None
                    if i < len(targets):
                        dest = targets[i]
                        if dest.kind == "name":
                            hint = dest[1]
                        elif dest.kind == "index" and dest[2].kind == "string":
                            hint = dest[2][1]
                    self.expression(value, hint)
            case ("callstmt", expr):
                self.expression(expr)
            case ("return", values):
                for value in values:
                    self.expression(value)
            case ("if", branches, otherwise):
                for condition, block in branches:
                    self.expression(condition)
                    self.block(block, scoped=True)
                if otherwise is not None:
                    self.block(otherwise, scoped=True)
            case ("do", block):
                self.block(block, scoped=True)
            case ("while", condition, block):
                self.expression(condition)
                self.block(block, scoped=True)
            case ("repeat", block, condition):
                previous = self.scope
                self.scope = self.scope.copy()
                self.block(block)
                self.expression(condition)
                self.scope = previous
            case ("fornum", name, begin, end, step, block):
                for value in (begin, end, step):
                    if value is not None:
                        self.expression(value)
                self.loop(node, [name], block)
            case ("forin", names, values, block):
                for value in values:
                    self.expression(value)
                self.loop(node, names, block)
            case ("break",):
                pass
            case _:
                raise ValueError(f"line {node.line}: unrecognized statement {node.kind}")

    def loop(self, node, names, body):
        previous = self.scope
        self.scope = self.scope.copy()
        self.declarations[id(node)] = [self.bind(name) for name in names]
        self.block(body)
        self.scope = previous


def literal(value):
    result = []
    for byte in value.encode("utf-8"):
        if byte in (34, 92):
            result.append("\\" + chr(byte))
        elif 0x20 <= byte <= 0x7e:
            result.append(chr(byte))
        else:
            result.append(f"\\{byte:03o}")
    return '"' + "".join(result) + '"'


def numeric_literal(token):
    if token.lower().startswith("0x"):
        number = float.fromhex(token)
        return number.hex()
    if re.fullmatch(r"\d+", token):
        return token + ".0"
    return token


MATH = frozenset((
    "abs", "acos", "asin", "atan", "atan2", "ceil", "cos", "deg", "floor",
    "max", "min", "rad", "sin", "sqrt", "tan", "huge", "pi",
))


class Emitter:
    def __init__(self, analysis):
        self.analysis = analysis
        self.lines = []
        self.depth = 0
        self.serial = 0

    def write(self, line):
        self.lines.append("    " * self.depth + line)

    def enter(self, line):
        self.write(line)
        self.depth += 1

    def exit(self, line="}"):
        self.depth -= 1
        self.write(line)

    def temp(self, prefix):
        self.serial += 1
        return f"_{prefix}{self.serial}"

    def math(self, node):
        # Only immutable lexical aliases and fields of the audited math table
        # specialize to unboxed arithmetic. Other calls retain argument rows.
        if node.kind == "name":
            binding = self.analysis.bindings[id(node)]
            if binding and not binding.assigned and binding.initial:
                return self.math(binding.initial)
        elif node.kind == "index":
            base, key = node[1:]
            if (base.kind == "name" and base[1] == "math" and
                self.analysis.bindings[id(base)] is None and key.kind == "string" and key[1] in MATH):
                return key[1]
        elif node.kind == "binary" and node[1] == "or":
            # Different host names for the same two-argument function.
            if self.math(node[2]) == "atan2" and self.math(node[3]) == "atan":
                return "atan2"
        return None

    def math_call(self, callee, args):
        name = self.math(callee)
        single_last = args and (args[-1].kind != "call" or self.math_call(*args[-1][1:]) is not None)
        if name in ("min", "max") and len(args) == 2 and single_last:
            return f"std::{name}({self.number(args[0])}, {self.number(args[1])})"
        if name in ("deg", "rad") and len(args) == 1:
            scale = "180.0 / pi" if name == "deg" else "pi / 180.0"
            return f"({self.number(args[0])} * ({scale}))"
        if name in ("atan", "atan2") and len(args) in (1, 2) and single_last:
            args_cpp = [self.number(arg) for arg in args]
            if len(args) == 1:
                args_cpp.append("1.0")
            return f"std::atan2({', '.join(args_cpp)})"
        if name in MATH and name not in ("min", "max", "huge", "pi", "deg", "rad", "atan", "atan2"):
            # Unary built-ins ignore extra returns from their last argument.
            if len(args) == 1:
                return f"std::{name}({self.number(args[0])})"
        return None

    def math_constant(self, node):
        name = self.math(node)
        if name == "huge":
            return "std::numeric_limits<double>::infinity()"
        if name == "pi":
            return "pi"
        return None

    def number(self, node):
        match tuple(node):
            case ("number", token):
                return numeric_literal(token)
            case ("group", expr):
                return self.number(expr)
            case ("unary", "#", expr):
                return f"static_cast<double>(ctx.length({self.expr(expr)}))"
            case ("unary", "-", expr):
                return f"(-{self.number(expr)})"
            case ("binary", ("+" | "-" | "*" | "/") as operator, left, right):
                return f"({self.number(left)} {operator} {self.number(right)})"
            case ("binary", "^" | "%", left, right):
                if node[1] == "^" and right.kind == "number" and float(right[1]) == 2.0:
                    return f"square({self.number(left)})"
                op = "std::pow" if node[1] == "^" else "modulo"
                return f"{op}({self.number(left)}, {self.number(right)})"
            case ("call", callee, args):
                if special := self.math_call(callee, args):
                    return special
        if constant := self.math_constant(node):
            return constant
        return f"({self.expr(node, numeric=False)}).number()"

    def condition(self, node):
        match tuple(node):
            case ("group", expr):
                return self.condition(expr)
            case ("bool", value):
                return str(value).lower()
            case ("nil",):
                return "false"
            case ("unary", "not", expr):
                return f"!({self.condition(expr)})"
            case ("binary", "and" | "or", left, right):
                op = "&&" if node[1] == "and" else "||"
                return f"({self.condition(left)} {op} {self.condition(right)})"
            case ("binary", ("==" | "~=" | "<" | "<=" | ">" | ">=") as operator, left, right):
                if operator == "~=":
                    operator = "!="
                if operator in (">", ">="):
                    operator = "<" if operator == ">" else "<="
                    left, right = right, left
                return f"({self.expr(left)} {operator} {self.expr(right)})"
            case _:
                return f"({self.expr(node)}).truth()"

    def row(self, values):
        if values and values[-1].kind == "call":
            call = self.multi(values[-1])
            if len(values) == 1:
                return call
            return f"join({{ Row{{{', '.join(map(self.expr, values[:-1]))}}}, {call} }})"
        return f"Row{{{', '.join(map(self.expr, values))}}}"

    def multi(self, node):
        assert node.kind == "call", node
        callee, values = node[1:]
        if special := self.math_call(callee, values):
            return f"Row{{Value{{{special}}}}}"
        if target := self.analysis.calls.get(id(callee)):
            captures = "".join(", " + binding.name for binding in target.captures)
            return f"{target.name}(ctx, {self.row(values)}{captures})"
        # A call's arguments are evaluated only after its callee, left to
        # right including the potentially multi-valued last expression.
        return f"call(ctx, {{ {self.expr(callee)}, {self.row(values)} }})"

    def closure(self, node):
        function = self.analysis.closures[id(node)]
        captures = ", ".join(item.name for item in function.captures)
        forwarding = f", {captures}" if captures else ""
        return (
            f"ctx.function([{captures}](Context& host, const Row& args) {{ "
            f"return {function.name}(host, args{forwarding}); }}, {{{captures}}})"
        )

    def table(self, entries):
        if all(key is None for key, _ in entries):
            return f"ctx.table({self.row([value for _, value in entries])})" if entries else "ctx.table()"
        table = self.temp("table")
        result = [f"([&] {{ auto {table} = ctx.table();"]
        count = 0
        for i, (key, value) in enumerate(entries):
            if key is None:
                count += 1
                index = f"Value{{{count}}}"
                if i + 1 == len(entries) and value.kind == "call":
                    result.append(f"appendArray(ctx, {table}, {count}, {self.multi(value)});")
                    continue
            else:
                index = self.expr(key)
            result.append(f"put(ctx, {{ {table}, {index}, {self.expr(value)} }});")
        result.append(f"return {table}; }}())")
        return " ".join(result)

    def expr(self, node, numeric=True):
        match tuple(node):
            case ("name", name):
                binding = self.analysis.bindings[id(node)]
                return binding.get() if binding else f"ctx.global({literal(name)})"
            case ("number", token):
                return f"Value{{{numeric_literal(token)}}}"
            case ("string", value):
                return f"Value{{{literal(value)}}}"
            case ("nil",):
                return "Value{}"
            case ("bool", value):
                return f"Value{{{str(value).lower()}}}"
            case ("index", base, key):
                if numeric and (constant := self.math_constant(node)):
                    return f"Value{{{constant}}}"
                return f"ctx.get({self.expr(base)}, {self.expr(key)})"
            case ("group", expr):
                return self.expr(expr)
            case ("function", _, _):
                return self.closure(node)
            case ("table", entries):
                return self.table(entries)
            case ("call", callee, values):
                if numeric and (special := self.math_call(callee, values)):
                    return f"Value{{{special}}}"
                return f"{self.multi(node)}[0]"
            case ("unary", "not", _):
                return f"Value{{{self.condition(node)}}}"
            case ("unary", "#" | "-", _):
                return f"Value{{{self.number(node)}}}"
            case ("binary", "and" | "or", left, right):
                condition = self.temp("operand")
                check = condition + ".truth()"
                if node[1] == "or":
                    check = "!" + check
                return (f"([&] {{ const Value {condition} = {self.expr(left)}; "
                        f"return {check} ? {self.expr(right)} : {condition}; }}())")
            case ("binary", "==" | "~=" | "<" | "<=" | ">" | ">=", _, _):
                return f"Value{{{self.condition(node)}}}"
            case ("binary", "..", left, right):
                return f"concat(ctx, {{ {self.expr(left)}, {self.expr(right)} }})"
            case ("binary", "+" | "-" | "*" | "/" | "^" | "%", _, _):
                return f"Value{{{self.number(node)}}}"
            case _:
                raise ValueError(f"line {node.line}: unsupported expression {node}")

    def declare(self, binding, initializer="Value{}"):
        if binding.captured:
            self.write(f"auto* {binding.name} = ctx.cell({initializer});")
        else:
            self.write(f"Value {binding.name} = {initializer};")

    def assign(self, target, value, address=None):
        if target.kind == "name":
            binding = self.analysis.bindings[id(target)]
            if binding is None:
                self.write(f"ctx.setGlobal({literal(target[1])}, {value});")
            else:
                self.write(f"{binding.get()} = {value};")
        elif address:
            table, key = address
            self.write(f"ctx.set({table}, {key}, {value});")
        else:
            self.write(f"put(ctx, {{ {self.expr(target[1])}, {self.expr(target[2])}, {value} }});")

    def statement(self, node):
        match tuple(node):
            case ("local", _, values):
                bindings = self.analysis.declarations[id(node)]
                if not values:
                    for binding in bindings:
                        self.declare(binding)
                elif len(bindings) == len(values) == 1:
                    if bindings[0].materialized or values[0].kind != "function":
                        self.declare(bindings[0], self.expr(values[0]))
                else:
                    temporary = self.temp("values")
                    self.write(f"const auto {temporary} = {self.row(values)};")
                    for i, binding in enumerate(bindings):
                        self.declare(binding, f"{temporary}[{i}]")
            case ("localfunc", _, function):
                binding = self.analysis.declarations[id(node)][0]
                if not binding.materialized:
                    return
                if binding in self.analysis.closures[id(function)].captures:
                    self.declare(binding)
                    self.write(f"{binding.get()} = {self.closure(function)};")
                else:
                    self.declare(binding, self.closure(function))
            case ("assign", targets, values):
                if len(targets) == len(values) == 1:
                    self.assign(targets[0], self.expr(values[0]))
                else:
                    self.enter("{")
                    addresses = []
                    for target in targets:
                        address = None
                        if target.kind == "index":
                            obj, key = self.temp("table"), self.temp("key")
                            self.write(f"const Value {obj} = {self.expr(target[1])};")
                            self.write(f"const Value {key} = {self.expr(target[2])};")
                            address = obj, key
                        addresses.append(address)
                    temporary = self.temp("values")
                    self.write(f"const auto {temporary} = {self.row(values)};")
                    for i in reversed(range(len(targets))):
                        self.assign(targets[i], f"{temporary}[{i}]", addresses[i])
                    self.exit()
            case ("callstmt", call):
                self.write(f"{self.multi(call)};")
            case ("return", values):
                self.write(f"return {self.row(values)};")
            case ("break",):
                self.write("break;")
            case ("do", block):
                self.enter("{")
                self.block(block)
                self.exit()
            case ("while", condition, block):
                self.enter(f"while ({self.condition(condition)}) {{")
                self.block(block)
                self.exit()
            case ("repeat", block, condition):
                self.enter("for (;;) {")
                self.block(block)
                self.write(f"if ({self.condition(condition)}) break;")
                self.exit()
            case ("if", branches, otherwise):
                for i, (condition, block) in enumerate(branches):
                    leader = "if" if i == 0 else "else if"
                    self.enter(f"{leader} ({self.condition(condition)}) {{")
                    self.block(block)
                    self.exit()
                if otherwise is not None:
                    self.enter("else {")
                    self.block(otherwise)
                    self.exit()
            case ("fornum", _, begin, end, step, block):
                cursor, bound, delta = self.temp("index"), self.temp("limit"), self.temp("stride")
                self.enter("{")
                self.write(f"double {cursor} = {self.number(begin)};")
                self.write(f"const double {bound} = {self.number(end)};")
                if step is None:
                    self.enter(f"for (; {cursor} <= {bound}; ++{cursor}) {{")
                else:
                    self.write(f"const double {delta} = {self.number(step)};")
                    self.write(f"if ({delta} == 0) throw std::runtime_error(\"zero loop stride\");")
                    self.enter(
                        f"for (; {delta} > 0 ? {cursor} <= {bound} : {cursor} >= {bound};"
                        f" {cursor} += {delta}) {{"
                    )
                self.declare(self.analysis.declarations[id(node)][0], f"Value{{{cursor}}}")
                self.block(block)
                self.exit()
                self.exit()
            case ("forin", _, values, block):
                self.iterator(node, values, block)
            case _:
                raise ValueError(f"line {node.line}: unsupported statement {node}")

    def iterator(self, node, values, block):
        if len(values) != 1 or values[0].kind != "call":
            raise ValueError(f"line {node.line}: unsupported iterator expression")
        callee, args = values[0][1:]
        if (callee.kind != "name" or self.analysis.bindings[id(callee)] is not None
            or callee[1] not in ("ipairs", "pairs") or len(args) != 1):
            raise ValueError(f"line {node.line}: unsupported iterator call")
        pair = self.temp("entry")
        bindings = self.analysis.declarations[id(node)]
        if callee[1] == "pairs":
            self.enter(f"for (const auto& {pair} : ctx.pairs({self.expr(args[0])})) {{")
            for i, binding in enumerate(bindings):
                self.declare(binding, f"{pair}.{'first' if i == 0 else 'second'}" if i <= 1 else "Value{}")
            self.block(block)
            self.exit()
        else:
            table, cursor = self.temp("table"), self.temp("index")
            self.enter("{")
            self.write(f"const Value {table} = {self.expr(args[0])};")
            self.enter(f"for (int {cursor} = 1;; ++{cursor}) {{")
            self.write(f"const Value {pair} = ctx.get({table}, Value{{{cursor}}});")
            self.write(f"if ({pair}.isNil()) break;")
            for i, binding in enumerate(bindings):
                initializer = f"Value{{{cursor}}}" if i == 0 else pair if i == 1 else "Value{}"
                self.declare(binding, initializer)
            self.block(block)
            self.exit()
            self.exit()

    def block(self, nodes):
        for node in nodes:
            self.statement(node)

    def signature(self, function):
        captures = "".join(f", Cell* {binding.name}" for binding in function.captures)
        return f"Row {function.name}(Context& ctx, const Row& args{captures})"

    def function(self, function):
        node = function.node
        self.write(f"// IAS reference, line {node.line}")
        self.enter(self.signature(function) + " {")
        for i, param in enumerate(function.params):
            self.declare(param, f"args[{i}]")
        self.block(node[2])
        if not node[2] or node[2][-1].kind != "return":
            self.write("return {};")
        self.exit()
        self.write("")


PREAMBLE = """// IAS secondary motion compiled by tools/native-port/emit.py.
#pragma once

#include "secondary_value.hpp"
#include "secondary_builtins.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

namespace ias::game::secondary {
namespace compiled {
constexpr double pi = 3.141592653589793238462643383279502884;
inline double square(double value) { return value * value; }
inline double modulo(double value, double divisor) {
    auto remainder = std::fmod(value, divisor);
    if ((remainder > 0 && divisor < 0) || (remainder < 0 && divisor > 0))
        remainder += divisor;
    return remainder;
}
struct Call {
    Value function;
    Row arguments;
};
inline Row call(Context& ctx, Call expression) {
    return ctx.invoke(expression.function, expression.arguments);
}
struct Results {
    Row first, last;
};
inline Row join(Results values) {
    values.first.append(values.last);
    return std::move(values.first);
}
inline Value concat(Context& ctx, const std::array<Value, 2>& operands) {
    return concatenate(ctx, operands[0], operands[1]);
}
inline void put(Context& ctx, const std::array<Value, 3>& fields) {
    ctx.set(fields[0], fields[1], fields[2]);
}
inline void appendArray(Context& ctx, Value table, int index, const Row& entries) {
    for (std::size_t i = 0; i < entries.size(); ++i, ++index)
        ctx.set(table, Value{index}, entries[i]);
}
"""


def emit(program, output):
    analysis = Analysis(program)
    header = Emitter(analysis)
    header.lines.extend(PREAMBLE.splitlines())
    header.write("")
    for function in analysis.functions[1:]:
        header.write(header.signature(function) + ";")
    header.write("} // namespace compiled")
    header.write("")
    header.write("Value loadSolver(Context& ctx);")
    header.write("} // namespace ias::game::secondary")
    output.mkdir(parents=True, exist_ok=True)
    save(output / "secondary_solver.hpp", header)

    # Partition by generated size instead of function count. Setup, contacts
    # and ordered scheduling have a few disproportionately large functions.
    definitions = []
    for function in analysis.functions[1:]:
        body = Emitter(analysis)
        body.function(function)
        definitions.append(body.lines)
    target = sum(map(len, definitions)) / 8
    cursor = 0
    for i in range(8):
        writer = Emitter(analysis)
        writer.write("// IAS secondary motion compiled by tools/native-port/emit.py.")
        writer.write('#include "secondary_solver.hpp"')
        writer.write("")
        writer.write("namespace ias::game::secondary::compiled {")
        size = 0
        while cursor < len(definitions) and (i == 7 or size < target):
            body = definitions[cursor]
            writer.lines.extend(body)
            size += len(body)
            cursor += 1
        writer.write("} // namespace ias::game::secondary::compiled")
        if i == 7:
            writer.write("")
            writer.write("namespace ias::game::secondary {")
            writer.enter("Value loadSolver(Context& ctx) {")
            writer.write("using namespace compiled;")
            # Module initialization shares expression-list semantics with a
            # normal function. The host receives the first result only.
            writer.enter("return ([&]() -> Row {")
            writer.block(program)
            writer.exit("}())[0];")
            writer.exit()
            writer.write("} // namespace ias::game::secondary")
        save(output / f"secondary_solver_{i}.cpp", writer)


def save(path, writer):
    contents = "\n".join(writer.lines) + "\n"
    if not path.is_file() or path.read_text(encoding="utf-8") != contents:
        path.write_text(contents, encoding="utf-8", newline="\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    options = parser.parse_args()
    emit(parse(options.source.read_text(encoding="utf-8")), options.output)


if __name__ == "__main__":
    main()
