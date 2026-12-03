#include<iostream>
#include<stack>
using namespace std;

bool isDigit(char c){
    return c >= '0' && c <= '9';
}

bool isOperator(char c){
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int priority(char c){
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}

bool applyOp(int a, int b, char op, int &result){
    if (op == '+') result =  a + b;
    else if (op == '-') result =  a - b;
    else if (op == '*') result = a * b;
    else if (op == '/') {
        if (b == 0){
            return false;
        }
        result =  a / b;
    }
    else return false;
    return true;
}

bool processTop(stack<int> &values, stack<int> &ops){
    if (values.size() < 2 || ops.empty()) return false;
    
    int b = values.top();
    values.pop();
    int a = values.top();
    values.pop();
    char op = ops.top();
    ops.pop();
    
    int result = 0;
    if (!applyOp(a,b, op, result)) return false;
    
    values.push(result);
    return true;
}

int main(){
    stack<int> values;
    stack<int> ops;
    int num;
    char op;
    bool ok = true;
    cin >> num;
    cin >> op;
    values.push(num);
    
    while (ok && op != '='){
        if (!isOperator(op)){
            ok = false;
            break;
        }
        
        while (ok && !ops.empty() && priority(ops.top()) >= priority(op)){
            ok = processTop(values, ops);
        }
        if (!ok) break;
        ops.push(op);
        
        if (!(cin >> num)){
            ok = false;
            break;
        }
        values.push(num);

        if (!(cin >> op)){
            ok = false;
            break;        }
    }
    
    while (ok && !ops.empty()){
        ok = processTop(values, ops);
    }
    
    if (ok && values.size() == 1) cout << "= " << values.top() << endl;
    else cout << "error" << endl;
    
}

