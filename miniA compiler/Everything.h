#pragma once
#include <sstream>
#include <string>
#include <vector>



std::vector<std::string> tokenize(const std::string& src) {
    std::vector<std::string> tokens;
    std::istringstream stream(src);
    for (std::string tok; stream >> tok; ) tokens.push_back(tok);
    tokens.push_back("EOF");
    return tokens;
}
struct node{
    std::string type;
    std::string val;
    std::vector<node*> children;
    ~node() {
        for (node* v : children) {
            delete v;
        }
    }
};

void printAst(node* n, std::string header = "", bool isLast = true,bool isStart = true) {
    std::string base;
    base = header + "|__";
    if (isStart) { base = header + "---"; }
    std::cout << base + n->type + (n->val != "" ? " : " : "   ") + n->val + "\n";
    std::string start = (!isLast ? "|  " : "   ");
    for (size_t i = 0; i < n->children.size();i++) {
        printAst(n->children[i], header + start, i == n->children.size() - 1,false);
    }
}

class parser {
public:
    std::vector<std::string> input;
    size_t pos = 0;
    node* ast = new node();
    parser(std::vector<std::string> in) {
        ast->type = "prg";
        ast->val = "AST";
        input = in;
        while (input[pos] != "EOF") {
            if (input[pos] == "fn") {
                ast->children.push_back(parseFunction());
                continue;
            }
            std::cout << "endOfFile";
            expect("EOF");
        }
    }
private:
    node* parseFunction() {
        node* function = new node();
        expect("fn");
        function->type = "Function";
        function->val = consume();

        expect("(");
        node* args = new node();
        args->type = "args";
        while (true) {
            if (peek() == ")") {
                break;
            }
            if (peek() == "EOF") {
                std::cerr << "No termination of arguments in function: " + function->val;
                exit(1);
            }
            node* arg = new node();
            arg->type = "arg";
            arg->val = consume();
            args->children.push_back(arg);

        }
        expect(")");
        function->children.push_back(args);
        
        function->children.push_back(parseBlock());
        
        return function;
    }
    node* parseBlock() {
        expect("{");
        node* block = new node();
        block->type = "block";
        node* statements = new node();
        statements->type = "statements";
        node* vars = new node();
        vars->type = "vars";
        while (true) {
            if (peek() == "}") {
                break;
            }
            if (peek() == "EOF") {
                std::cerr << "No termination of statements in block";
                exit(1);
            }
            if (peek() == "newVar") {
                node* var = parseNewVar();
                vars->children.push_back(var);
                continue;
            }
            node* statement = parseStatement();
            statements->children.push_back(statement);
        }
        expect("}");
        block->children.push_back(vars);
        block->children.push_back(statements);
        return block;
    }
    node* parseNewVar() {
        expect("newVar");
        node* newVar = new node();
        newVar->type = "var";
        newVar->val = consume();
        expect(";");
        return newVar;
    }
    node* parseStatement() {
        node* statement = nullptr;

        if (peek("if")) {
            statement = parseIf();
        }
        else if (peek("while")) {
            statement = parseWhile();
        }
        else if (peek("(")) {
            statement = parseFunctionCall();
            expect(";");
        }
        else if (peek("=", 1)) {
            statement = parseAssign();
            expect(";");
        }
        else if (peek("return")) {
            statement = parseReturn();
            expect(";");
        }
        else {
            expect("crash");
        }

        return statement;
    }
    node* parseIf() {
        node* ifNode = new node();
        node* rhsn = new node();
        node* lhsn = new node();
        node* opn = new node();
        expect("if");
        expect("(");
        std::string lhs;
        std::string rhs;
        std::string op;
        rhsn->type = "var";
        lhsn->type = "var";
        opn->type = "binOp";
        lhs = consume();
        op = consume();
        rhs = consume();
        expect(")");
        node* block = parseBlock();
        rhsn->val = rhs;
        lhsn->val = lhs;
        opn->val = op;

        ifNode->children.push_back(lhsn);
        ifNode->children.push_back(rhsn);
        ifNode->children.push_back(opn);
        ifNode->children.push_back(block);
        ifNode->type = "if";


        return ifNode;
    }
    node* parseWhile() {
        node* whileNode = new node();
        node* rhsn = new node();
        node* lhsn = new node();
        node* opn = new node();
        expect("while");
        expect("(");
        std::string lhs;
        std::string rhs;
        std::string op;
        rhsn->type = "var";
        lhsn->type = "var";
        opn->type = "binOp";
        lhs = consume();
        op = consume();
        rhs = consume();
        expect(")");
        node* block = parseBlock();
        rhsn->val = rhs;
        lhsn->val = lhs;
        opn->val = op;

        whileNode->children.push_back(lhsn);
        whileNode->children.push_back(rhsn);
        whileNode->children.push_back(opn);
        whileNode->children.push_back(block);
        whileNode->type = "While";


        return whileNode;
    }
    node* parseAssign() {
        node* assign = newNode("assign", "");
        assign->children.push_back(newNode("var", consume()));
        expect("=");
        node* statement = nullptr;
        if (peek("(")) {
            statement = parseFunctionCall();
        }
        else if (peek("[")) {
            statement = parseMath();
        }
        else {
            statement = newNode("var", consume());
        }
        assign->children.push_back(statement);
        
        return assign;
    }
    node* parseReturn() {
        node* ret = newNode("return", "");
        expect("return");
        node* statement = nullptr;
        if (peek("(")) {
            statement = parseFunctionCall();
        }
        else if (peek("[")) {
            statement = parseMath();
        }
        else {
            statement = newNode("var", consume());
        }
        ret->children.push_back(statement);

        return ret;
    }
    node* parseMath() {
        node* math = newNode("math","");
        expect("[");
        node* lhs = nullptr;
        if (peek("[")) {
            lhs = parseMath();
        }
        else if (peek("(")) {
            lhs = parseFunctionCall();
        }
        else {
            lhs = newNode("var", consume());
        }
        node* op = newNode("binOp", consume());
        node* rhs = nullptr;
        if (peek("[")) {
            rhs = parseMath();
        }
        else if (peek("(")) {
            rhs = parseFunctionCall();
        }
        else {
            rhs = newNode("var", consume());
        }
        expect("]");
        math->children.push_back(lhs);
        math->children.push_back(rhs);
        math->children.push_back(op);
        return math;
    }
    node* parseFunctionCall() {
        
        expect("(");

        node* funCall = newNode("functionCall",consume());
        node* args = new node();
        args->type = "args";
        while (true) {
            if (peek() == ")") {
                break;
            }
            else if (peek() == "EOF") {
                std::cerr << "No termination of arguments in function Call: " + funCall->val;
                exit(1);
            }
            else if (peek("[")) {
                args->children.push_back(parseMath());
                continue;
            }
            else if (peek("(")) {
                args->children.push_back(parseFunctionCall());
                continue;
            }
            node* arg = new node();
            arg->type = "var";
            arg->val = consume();
            args->children.push_back(arg);

        }
        expect(")");
        funCall->children.push_back(args);

        return funCall;
    }
    


   _NODISCARD std::string peek(int amount = 0) { return input[pos+amount]; }
   _NODISCARD bool peek(std::string oth,int amount = 0) { return (input[pos + amount] == oth); }

    std::string consume() { return input[pos++]; }
    std::string expect(std::string thing) {
        if (input[pos] != thing) { 
            std::cerr << "excpected: " + thing + " ,got: " + input[pos];
            exit(1);
        }
        return input[pos++];
    }
    node* newNode(std::string type, std::string val) {
        node* n = new node();
        n->type = type;
        n->val = val;
        return n;
    }
};