#!/usr/bin/env python3
"""
angr-symbolic MCP server — exposes angr's symbolic execution to the LLM.

Complements the official static angr.mcp server. Gives the enhanced agent the
"full toolchain": static analysis (angr.mcp) + symbolic execution (this server).

Tools:
  - find_stdin_for_output: find input (on stdin) that makes the program print a
    target string (e.g. "Accepted"), optionally avoiding a failure string.
  - find_argv_for_output: same, but the input is a single command-line argument.

Run (stdio): angr-venv/bin/python scripts/angr_symbolic_mcp.py
"""
import logging
import threading

logging.getLogger("angr").setLevel(logging.ERROR)
logging.getLogger("cle").setLevel(logging.ERROR)
logging.getLogger("pyvex").setLevel(logging.ERROR)

import angr
from angr import claripy  # angr 10 exposes claripy as a submodule
from fastmcp import FastMCP

mcp = FastMCP("angr-symbolic")

MAX_STEPS = 400  # safety cap on symbolic exploration depth


def _explore(simgr, success: str, fail: str):
    succ = success.encode()
    bad = fail.encode() if fail else None

    def is_found(s):
        try:
            return succ in s.posix.dumps(1)
        except Exception:
            return False

    def is_avoid(s):
        if not bad:
            return False
        try:
            return bad in s.posix.dumps(1)
        except Exception:
            return False

    simgr.explore(find=is_found, avoid=is_avoid, num_find=1, step_func=_cap)
    return simgr


def _cap(simgr):
    # abandon if exploration runs away
    if simgr.active and getattr(simgr, "_angr_sym_steps", 0) > MAX_STEPS:
        simgr.move(from_stash="active", to_stash="deadended")
    simgr._angr_sym_steps = getattr(simgr, "_angr_sym_steps", 0) + 1
    return simgr


def _run_with_timeout(fn, timeout_s):
    result = {}

    def target():
        try:
            result["value"] = fn()
        except Exception as e:  # pragma: no cover
            result["error"] = f"{type(e).__name__}: {e}"

    t = threading.Thread(target=target, daemon=True)
    t.start()
    t.join(timeout_s)
    if t.is_alive():
        return {"found": False, "error": f"timeout after {timeout_s}s"}
    if "error" in result:
        return {"found": False, "error": result["error"]}
    return result.get("value", {"found": False, "error": "no result"})


@mcp.tool
def find_stdin_for_output(binary_path: str, success: str, fail: str = "",
                          timeout_s: int = 120) -> dict:
    """Find input on STDIN that makes the binary print `success` (e.g. "Accepted").

    binary_path: absolute path to the ELF.
    success: substring the accepted path prints.
    fail: optional substring the rejected path prints (states printing it are pruned).
    Returns the concrete stdin bytes that reach the success output, or found=False.
    """
    def work():
        proj = angr.Project(binary_path, auto_load_libs=False)
        state = proj.factory.full_init_state(
            stdin=angr.SimFileStream(name="stdin", has_end=False))
        simgr = proj.factory.simgr(state)
        _explore(simgr, success, fail)
        if simgr.found:
            s = simgr.found[0]
            data = s.posix.dumps(0)
            return {"found": True,
                    "stdin_bytes": data.decode("latin1"),
                    "stdin_repr": repr(data)}
        return {"found": False, "note": "no accepting input found within limits"}
    return _run_with_timeout(work, timeout_s)


@mcp.tool
def find_argv_for_output(binary_path: str, success: str, fail: str = "",
                         arg_len: int = 16, timeout_s: int = 120) -> dict:
    """Find a single command-line ARGUMENT that makes the binary print `success`.

    binary_path: absolute path to the ELF.
    success: substring the accepted path prints.
    fail: optional substring of the rejected path (pruned).
    arg_len: symbolic length of argv[1] to try.
    Returns the concrete argument bytes, or found=False.
    """
    def work():
        proj = angr.Project(binary_path, auto_load_libs=False)
        arg = claripy.BVS("arg", arg_len * 8)
        state = proj.factory.full_init_state(args=[binary_path, arg])
        simgr = proj.factory.simgr(state)
        _explore(simgr, success, fail)
        if simgr.found:
            s = simgr.found[0]
            val = s.solver.eval(arg, cast_to=bytes)
            return {"found": True,
                    "argv1_bytes": val.decode("latin1"),
                    "argv1_repr": repr(val)}
        return {"found": False, "note": "no accepting argument found within limits"}
    return _run_with_timeout(work, timeout_s)


if __name__ == "__main__":
    mcp.run()  # stdio by default
