#include <iostream>
#include <vector>
#include <sstream>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <string>
using namespace std;

int pos = 0;
string id,num;

vector<string> code;

bool S(vector<string> i);
bool D(vector<string> i);
bool P(vector<string> i);
bool O(char op);

bool parser(vector<string> i){
    while(pos < i.size()){
        if(!S(i)) return false;
    }
    return true;
}

bool S(vector<string> i){
    if(i[pos] == "let"){
        return D(i);
    }else if(i[pos] == "print"){
        return P(i);
    }else{
        return false;
    }
    return false;
}

bool A(vector<string> i);

bool D(vector<string> i){
    if(i[pos] == "let"){
        pos++;
        return A(i);
    }else{
        return false;
    }
    return false;
}

bool P(vector<string> i){
    if(i[pos] == "print"){
        pos++;
        if(i[pos].size() == 1 && islower(i[pos][0])){
            string var = i[pos];
            pos++;
            code.push_back("cout << "+var+" <<endl;");
            return true;
        }else if(i[pos].size() == 1 && isdigit(i[pos][0])){
            string var = i[pos];
            pos++;
            code.push_back("cout << "+var+" <<endl;");
            return true;
        }else if(i[pos].size() >= 2 && i[pos][0] == '"' && i[pos].back() == '"'){
            string literal = i[pos];
            pos++;
            code.push_back("cout<< "+literal+"<<endl;");
            return true;
        }
    }
    return false;
}

bool A(vector<string> i){
    if(i[pos].size() == 1 && islower(i[pos][0])){
        id = i[pos];
        pos++;
        if(i[pos] == "="){
            pos++;
            if(i[pos].size() == 1 && isdigit(i[pos][0])){
                string firstNum = i[pos];
                pos++;
                if(i[pos].size() == 1 && O(i[pos][0])){
                    char op = i[pos][0]; 
                    pos++;
                    if(i[pos].size() == 1 && isdigit(i[pos][0])){
                        string secondNum = i[pos];
                        pos++;
                        code.push_back("int "+id+" = "+firstNum+" "+op+" "+secondNum+";");
                        return true;
                    }
                }else{
                    code.push_back("int "+id+" = "+firstNum+";");
                    return true;
                }
            }else if(i[pos].size() == 1 && islower(i[pos][0])){
                string firstNum = i[pos];
                pos++;
                if(i[pos].size() == 1 && O(i[pos][0])){
                    char op = i[pos][0];
                    pos++;
                    if(i[pos].size() == 1 && islower(i[pos][0])){
                        string secondNum = i[pos];
                        pos++;
                        code.push_back("int "+id+" = "+firstNum+" "+op+" "+secondNum+";");
                        return true;
                    }
                }else{
                    code.push_back("int "+id+" = "+firstNum+";");
                    return true;
                }
            }
        }
    }else{
        return false;
    }
    return false;
}

bool O(char op){
    if(op == '+' || op == '-' || op == '*' || op == '/' || op == '%'){
        return true;
    }
    return false;
}

vector<string> lex(string inp){
    vector<string> temp;
    stringstream s(inp);
    string token;
    while(s >> token){
        temp.push_back(token);
    }
    return temp;
}

int main() {
    cout<<"Enter Your Program: "<<endl;
    string input,line;
    while(true){
        getline(cin,line);
        if(line.empty()){
            break;
        }
        input += line+" ";
    }
    vector<string> tokens = lex(input);
    bool ans = parser(tokens);
    if(ans == true && pos == tokens.size()){
        cout<<"Valid Syntax!"<<endl;
        cout<<"Output: "<<endl;
        ofstream file("output.cpp");
        file << "#include<iostream>" <<endl;
        file << "using namespace std;" << endl;
        file << "int main(){" << endl;
        for(auto &line : code){
            file << line << endl;
        }
        file<< "return 0;" <<endl;
        file<< "}" <<endl;
        file.close();
        system("g++ output.cpp -o output");
        system("output.exe");
    }else{
        cout<<"Not Valid at "<<tokens[pos];
    }
    return 0;
}