"""Launch both Windows executables with the same application code."""
import sys
from pathlib import Path


def launch():
    # Use UTF-8 for pipes and redirected JSON regardless of the OEM code page.
    # The windowed bootloader sets stdin, stdout and stderr to None.
    for stream in (sys.stdout, sys.stderr):
        if stream is not None:
            stream.reconfigure(encoding="utf-8", errors="backslashreplace")
    if Path(sys.executable).stem.casefold().endswith("-cli"):
        if len(sys.argv) == 1:
            sys.argv.append("--help")
    elif len(sys.argv) > 1 and sys.argv[1] != "--gui":
        # Explorer's "Open with" passes a filename as the first argument.
        sys.argv.insert(1, "--gui")
    from convert import main
    return main()


if __name__ == "__main__":
    raise SystemExit(launch())
