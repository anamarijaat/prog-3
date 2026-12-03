#include<iostream>
#include<stack>
using namespace std;

bool isDigit(char c){
    return c >= '0' && c <= '9';
}

bool isOperator(char c){
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool applyOp(int a, int b, char op, int &result){
    if (op == '+') result = a + b;
    else if (op == '-') result = a - b;
    else if (op == '*') result = a * b;
    else if (op == '/') {
        if (b == 0){
            return false;
        }
        result = a / b;
    }
    else return false;
    return true;
}

bool processOp(stack<int> &values, char op){
    if (values.size() < 2) return false;

    int b = values.top();
    values.pop();
    int a = values.top();
    values.pop();

    int result = 0;
    if (!applyOp(a, b, op, result)) return false;

    values.push(result);
    return true;
}

int main(){
    stack<int> values;
    char c;
    bool ok = true;

    while (ok && cin >> c && c != '='){
        if (isDigit(c)){
            values.push(c - '0');
        }
        else if (isOperator(c)){
            ok = processOp(values, c);
        }
        else {
            ok = false;
        }
    }

    if (ok && values.size() == 1) cout << "= " << values.top() << endl;
    else cout << "error" << endl;

    return 0;
}

