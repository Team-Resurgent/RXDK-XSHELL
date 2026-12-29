"""Check src/cache_search.h on the PC: a title's utility partition is found.

The port once took the count of partitions for a size in bytes and divided it by
12, so the certification account search never looked in them.

Usage: python test_cache_search.py [c++ compiler]
"""
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

# Checked while compiling, so that no PC headers or libraries are needed.
HARNESS = r"""
#include "cache_search.h"

// As ReadCachePartitions: the count of titles, and their entries while they fit.
// The titles are 100, 101 and so on.
struct Record {
    unsigned long used;
    constexpr long operator()(CachePartition* entries, unsigned long size,
                              unsigned long* count) const
    {
        *count = 0;
        for (unsigned long i = 0; i < used; ++i) {
            if (entries && (*count + 1) * sizeof(CachePartition) <= size)
                entries[*count].titleId = 100 + i;
            ++*count;
        }
        return 0;
    }
};

static_assert(!HasCachePartition(Record{0}, 100), "no partitions in use");
static_assert(HasCachePartition(Record{1}, 100), "the only partition");
static_assert(!HasCachePartition(Record{1}, 101), "a title with none");
static_assert(HasCachePartition(Record{3}, 102), "the third");
static_assert(HasCachePartition(Record{4}, 103), "a fourth, past the console's list");
static_assert(HasCachePartition(Record{41}, 140), "the last");
"""


def main():
    root = Path(__file__).resolve().parent.parent
    compiler = sys.argv[1] if len(sys.argv) > 1 else next(
        (found for name in ("clang++", "g++") if (found := shutil.which(name))), None)
    if not compiler:
        raise SystemExit("no C++ compiler: pass its path")
    with tempfile.TemporaryDirectory() as work:
        source = Path(work) / "test.cpp"
        source.write_text(HARNESS)
        result = subprocess.run([compiler, "-std=c++20", "-fsyntax-only", "-I",
                                 str(root / "src"), str(source)])
    if not result.returncode:
        print("OK: partitions are found")
    sys.exit(result.returncode)


if __name__ == "__main__":
    main()
