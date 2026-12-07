#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "misc/common.h"
#include "chunk/chunk.h"
#include "compiler/compiler.h"
#include "debug/debug.h"
#include "vm/vm.h"

static void repl() {
    char line[1024];
    for (;;) {
        printf("> ");

        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break;
        }

        // interpret(line);
    }
}

static char *readFile(const char *path) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        fprintf(stderr, "Could not open file \"%s\".\n", path);
        exit(74);
    }

    fseek(file, 0L, SEEK_END); // переместиться в конец файла
    size_t fileSize = ftell(file);
    // считаем сколько байт мы уже считали, т.к сейчас мы в конце файла, то получаем размер файла
    rewind(file); // обратно в начало

    char *buffer = malloc(fileSize + 1); // выдяляем память под строку размером с длину файла
    if (buffer == NULL) {
        fprintf(stderr, "Not enough memory to read \"%s\".\n", path);
        exit(74);
    }
    size_t bytesRead = fread(buffer, sizeof(char), fileSize, file);
    if (bytesRead < fileSize) {
        fprintf(stderr, "Could not read file \"%s\".\n", path);
        exit(74);
    }
    buffer[bytesRead] = '\0';

    fclose(file);
    return buffer;
}

static void runFile(const char *path) {
    char *sourceCode = readFile(path);
    InterpretResult result = interpret(sourceCode);
    free(sourceCode);

    if (result == INTERPRET_COMPILE_ERROR) exit(65);
    if (result == INTERPRET_RUNTIME_ERROR) exit(70);
}

int main(int argc, const char *argv[]) {
    initVM();

//    interpret(
//      "var globalSet;"
//            "var globalGet;"
//
//            "fun main() {"
//                "var a = \"initial\";"
//
//                "fun set() { a = \"updated\"; }"
//                "fun get() { print a; }"
//
//                "globalSet = set;"
//                "globalGet = get;"
//            "}"
//
//            "main();"
//            "globalSet();"
//            "globalGet();"
//    );

//    interpret("class Pair {}\n"
//              "var pair = Pair();\n"
//              "pair.first = 1;\n"
//              "pair.second = 2;\n"
//              "print pair.first + pair.second;");

//    interpret("class Scone {\n"
//              "  topping(first, second) {\n"
//              "    print \"scone with \" + first + \" and \" + second;\n"
//              "  }\n"
//              "}\n"
//              "\n"
//              "var scone = Scone(); \n"
//              "scone.topping(\"berries\", \"cream\");");


    interpret("class CoffeeMaker {"
              "  init(coffee) {"
              "    this.coffee = coffee;"
              "  }"
              ""
              "  brew() {"
              "    print \"Enjoy your cup of \" + this.coffee;"
              "    // No reusing the grounds!"
              "    this.coffee = nil;"
              "  }"
              "}"
              "var maker = CoffeeMaker(\"coffee and chicory\");"
              "maker.brew();");


    freeVM();
    return 0;
}