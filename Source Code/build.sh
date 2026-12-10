set -euo pipefail

# validate command line args. 1 is required (input file)
if [ $# -lt 1 ]; then
  echo "Usage: ./build.sh <input-file>"
  echo "Example: ./build.sh testInput.swi"
  exit 1
fi
if [ ! -f "$1" ]; then
  echo "Input file not found: $1" >&2
  exit 1
fi

# convert input to absolte path to avoid input path from breaking
INPUT="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

SRC_DIR="$ROOT"

# skips folder we don't want to include during build
EXCLUDE_DIRS=("Test Suite" "build" ".git" "CMakeFiles") 
# skip file. GeneratedCode.cpp gets auto generated on every build
EXCLUDE_FILES=("GeneratedCode.cpp")

# check that compiler exists
if ! command -v clang++ >/dev/null 2>&1; then
  echo "clang++ not found. Install it first (e.g. 'sudo apt install clang' or 'xcode-select --install')." >&2
  exit 1
fi
CXX=clang++
export CXX

prune=()
for d in "${EXCLUDE_DIRS[@]}"; do
  [ ${#prune[@]} -gt 0 ] && prune+=( -o )
  prune+=( -name "$d" )
done

fileargs=()
for f in "${EXCLUDE_FILES[@]}"; do fileargs+=( ! -name "$f" ); done

# grab all cpp files we want to use
SOURCES=()
while IFS= read -r -d '' f; do SOURCES+=("$f"); done < <(
  find "$SRC_DIR" \( "${prune[@]}" \) -prune -o -type f -name '*.cpp' "${fileargs[@]}" -print0
)

INCLUDES=()
while IFS= read -r -d '' d; do INCLUDES+=(-I "$d"); done < <(
  find "$SRC_DIR" \( "${prune[@]}" \) -prune -o -type d -print0
)

if [ ${#SOURCES[@]} -eq 0 ]; then
  echo "No .cpp files found under: $SRC_DIR" >&2
  exit 1
fi

# Compile with clang++
echo "Compiling ${#SOURCES[@]} source files..."
"$CXX" -std=c++17 -Wall "${INCLUDES[@]}" "${SOURCES[@]}" -o compiler.exe \
  || { echo "Build failed" >&2; exit 1; }

echo "Build succeeded: compiler.exe"
./compiler.exe "$INPUT"