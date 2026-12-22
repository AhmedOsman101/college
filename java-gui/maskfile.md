# SmartPaint

## deps

> Download Maven dependencies and plugins into the local repository (run once before the offline tasks)

```bash
set -e
cd "$MASKFILE_DIR"
mvn -B dependency:go-offline
mvn -B compile
mvn -B org.codehaus.mojo:exec-maven-plugin:3.6.3:help
mvn -B org.openjfx:javafx-maven-plugin:0.0.8:help
```

## build

> Compile the project offline

```bash
set -e
cd "$MASKFILE_DIR"
mvn -o -q compile
```

## test

> Run the automated logic tests offline

```bash
set -e
cd "$MASKFILE_DIR"
mvn -o exec:java -Dexec.mainClass=smartpaint.tests.LogicTests
```

## demo

> Run the error-handling demo for M4 console evidence

```bash
set -e
cd "$MASKFILE_DIR"
mvn -o exec:java -Dexec.mainClass=smartpaint.demo.ErrorDemo
```

## run

> Launch the SmartPaint window

```bash
set -e
cd "$MASKFILE_DIR"
mvn -o javafx:run
```

## clean

> Remove build output (avoids the broken local mvn clean plugin)

```bash
set -e
cd "$MASKFILE_DIR"
rm -rf target
```

## verify

> Compile and run the automated tests

```bash
set -e
$MASK build
$MASK test
```

## zip

> Build the submission zip (excludes target/)

```bash
set -e
cd "$MASKFILE_DIR"
rm -f SmartPaint.zip
zip -r SmartPaint.zip pom.xml README.md src docs Task2_Answers.pdf
```
