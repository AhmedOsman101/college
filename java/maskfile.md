# Java Project

## build (path)

> Compile a Java file or all files in a directory

```bash
set -e
outDir="out"
mkdir -p "${outDir}"
# If path ends with .java, compile all .java files in its directory (classes in a package live together)
if [[ "${path}" == *.java ]]; then
  dir=$(dirname "${path}")
  javac -d "${outDir}" "src/${dir}"/*.java
elif [[ -d "src/${path}" ]]; then
  javac -d "${outDir}" "src/${path}"/*.java
else
  echo "error: no such file or directory: src/${path}" >&2
  exit 1
fi
```

## run (path)

> Compile and run a Java file

```bash
set -e
# Convert path to fully qualified class name: task_1/Main.java -> task_1.Main
className="${path%.java}"
className="${className//\//.}"
dir=$(dirname "${path}")
$MASK build "${dir}"
java -cp "out" "${className}"
```

## build-all

> Compile all Java files in src/ recursively

```bash
set -e
outDir="out"
mkdir -p "${outDir}"
find src -name '*.java' | xargs javac -d "${outDir}"
```

## run-all (path)

> Compile everything and run a Java file

```bash
set -e
if [[ -z "${path}" ]]; then
  echo "error: run-all requires a path argument, e.g. task_1/Main.java" >&2
  exit 1
fi
$MASK build-all
className="${path%.java}"
className="${className//\//.}"
java -cp "out" "${className}"
```
