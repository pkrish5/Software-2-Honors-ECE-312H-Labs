#include <iostream>
#include <cstring>
#include <map>
#include <stack>
#include <vector>
#include "Parse.h"

int evalExpression();

std::map<std::string, int> symbolTable;

void VarInput(){
    read_next_token();
    std::string Variable = next_token();
    if (symbolTable.find(Variable) != symbolTable.end()) {
        std::cout << "variable " << Variable << " incorrectly re-initialized" << std::endl;
    }
    int value = evalExpression();
    symbolTable[Variable] = value;  
}

int evalExpression(){
    read_next_token();
    //Base Case
    if(next_token_type == NUMBER){
        return token_number_value;
    }
    //Second Base Case if its a var
    else if (next_token_type == NAME) {
        std::string Variable = next_token();
        if (symbolTable.find(Variable) == symbolTable.end()) {
            std::cerr << "Error: Undefined variable '" << Variable << "'" << std::endl;
            return 0;
        }
        return symbolTable[Variable];
    }
    // Now different cases with symbols
    else if(next_token_type == SYMBOL){
        std::string symbol = next_token();
        // Prefix symbols
        if (symbol == "!" || symbol == "~") {
            int returnval = evalExpression();
            if (symbol == "!") return (returnval == 0) ? 1 : 0;
            if (symbol == "~") return -returnval;
        }
        else { 
            int leftcall = evalExpression();
            int rightcall = evalExpression();
            if (symbol == "+") return leftcall + rightcall;
            if (symbol == "-") return leftcall - rightcall;
            if (symbol == "*") return leftcall * rightcall;
            if (symbol == "/") return leftcall / rightcall;
            if (symbol == "%") return leftcall % rightcall;
            if (symbol == ">") return (leftcall > rightcall) ? 1 : 0;
            if (symbol == "<") return (leftcall < rightcall) ? 1 : 0;
            if (symbol == "<=") return (leftcall <= rightcall) ? 1 : 0;
            if (symbol == ">=") return (leftcall >= rightcall) ? 1 : 0;
            if (symbol == "==") return (leftcall == rightcall) ? 1 : 0;
            if (symbol == "!=") return (leftcall != rightcall) ? 1 : 0;
            if (symbol == "&&") return (leftcall != 0 && rightcall != 0) ? 1 : 0;
            if (symbol == "||") return (leftcall != 0 || rightcall != 0) ? 1 : 0;
        }
    }
    return 0;
}

void setInput(){
    read_next_token();
    std::string Variable = next_token();
    if(symbolTable.find(Variable) == symbolTable.end()) {
        std::cout << "variable " << Variable << " not declared" << std::endl;
       
    }
    int val = evalExpression();
    symbolTable[Variable] = val; // Override original value
}

void printText() {
    read_next_token();
    std::string text = next_token();
    
    // Check & remove quotes if present 
    if (text.length() >= 2 && text[0] == '"' && text[text.length()-1] == '"') {
        // Remove the surrounding quotes before printing
        text = text.substr(1, text.length() - 2);
    }
    std::cout << text;
}

void printOutput() {
    int result = evalExpression();
    std::cout << result;
}

void run() {
    read_next_token();
    
    while (next_token_type != END) {
        if (next_token_type == SYMBOL && strcmp(next_token(), "//") == 0) {
            skip_line();
            read_next_token();
            continue;
        }
        
        // Process commands
        if (next_token_type == NAME) {
            std::string command = next_token();
            
            if (command == "var") {
                VarInput();
            } 
            else if (command == "set") {
                setInput();
            }
            else if (command == "output") {
                printOutput();
            }
            else if (command == "text") {
                printText();
            }
            else {
                std::cerr << "Error: Unknown command '" << command << "'" << std::endl;
            }
        }
        else {
            std::cerr << "Error: Unexpected token type" << std::endl;
        }
        
        read_next_token();
    }
}

int main(void){
    set_input("test_grader.blip");
    run();
}
