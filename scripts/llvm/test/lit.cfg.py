# -*- Python -*-

import os

import lit.formats

from lit.llvm import llvm_config

# Configuration file for the 'lit' test runner.

config.name = 'Zephyr SDK LLVM'
config.test_format = lit.formats.ShTest(execute_external=False)
config.suffixes = ['.c', '.cpp', '.test']
config.excludes = ['CMakeLists.txt']
config.test_source_root = os.path.dirname(__file__)

llvm_config.use_default_substitutions()
llvm_config.use_clang()

config.environment["CLANG_NO_DEFAULT_CONFIG"] = "1"

config.substitutions.append((
    "%link_args",
    "-fno-exceptions -fno-rtti -nostartfiles "
    "-lcrt0-semihost -lsemihost -T picolibcpp.ld",
))
config.substitutions.append((
    "%cov_args",
    "-fprofile-instr-generate -fcoverage-mapping",
))
config.substitutions.append((
    "%run_qemu",
    os.path.join(
        config.test_source_root, "..", "test-support", "lit-exec-qemu.py"
    ),
))

if config.have_eld:
    config.available_features.add("eld")
llvm_config.with_environment("PATH", config.llvm_tools_dir, append_path=True)
