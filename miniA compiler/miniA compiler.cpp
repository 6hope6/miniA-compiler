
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
    std::cout << "---Help---\nusages:\nacc [filename].ama -[build target]\nacc [filename].ama (-lasm implied)\n";
    exit(0);
}
std::string rdFile(std::string& path) {
    std::ifstream f{ path };
    if (!f) {
        std::cerr << "failed to open file: " + path + "\n";
        exit(EXIT_FAILURE);
    }
    std::ostringstream in;
    in << f.rdbuf();
    
    std::string file = in.str();
    return file;
}
std::vector<std::string> getInputFiles(std::string ama) {
    std::stringstream buf;
    std::vector<std::string> inputFiles;
    for (char c : ama) {
        if (isspace(c)) {
            inputFiles.push_back(buf.str());
            buf.str("");
            buf.clear();
        }
        else {
            buf << c;
        }

    }
    if (buf.str() != "") {
        inputFiles.push_back(buf.str());
        buf.str("");
        buf.clear();
    }
    return inputFiles;
}

int main(int argc,char* argv[])
{
    build b = getBuild(argc, argv);
    std::string BuildFileBuf = rdFile(b.build);
    std::vector<std::string> files = getInputFiles(
        BuildFileBuf
    );
    
    for (std::string& file : files) {
        std::vector<std::string> tokens = tokenize(rdFile(file));
        parser p(tokens);
        printAst(p.ast);
    }
    
}
