
#include <iostream>
#include <fstream>
#include "Everything.h"


struct build {
    std::string build;
    std::string target;
};
build getBuild(int argc, char* argv[]) {
    if (argc == 1) {
        std::cout << "---Help---\nusages:\nacc [filename].ama -[build target]\nacc [filename].ama (-lasm implied)\n";
        exit(0);
    }
    if (argc == 2) {
        return { argv[1],"-Lasm" };
    }
    if (argc == 3) {
        return { argv[1],argv[2] };
    }
}
std::string rdFile(std::string path) {
    std::ifstream f{ "main.a" };

    std::ostringstream in;
    in << f.rdbuf();

    std::string file = in.str();
    return file;
}
std::vector<std::string> getInputFiles(std::string ama) {
    for (char c : ama) {

    }
}

int main(int argc,char* argv[])
{
    build b = getBuild(argc, argv);
    std::string BuildFileBuf = rdFile(b.build);
    std::vector<std::string> files = getInputFiles(
        BuildFileBuf
    );
    

    std::vector<std::string> tokens = tokenize(
       rdFile()
    );
    parser p(tokens);
    printAst(p.ast);
}
