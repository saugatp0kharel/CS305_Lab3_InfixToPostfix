#include <iostream>
#include <string.h>
#include <ctype.h>
using namespace std;

const int MAX = 100;

class Infix {
private:
    char target[MAX], stack[MAX];
    char *s, *t;
    int top;

public:
    Infix();                 // Constructor
    void setexpr(char *str); // Sets the input expression
    void push(char c);       // Push to stack
    char pop();              // Pop from stack
    void convert();          // Conversion logic
    int priority(char c);    // Operator precedence
    void show();             // Display output
};

// Constructor definition
Infix::Infix() {
    top = -1;
    strcpy(target, "");
    strcpy(stack, "");
    t = target;
    s = NULL;
}

void Infix::setexpr(char *str) {
    s = str;
}

void Infix::push(char c) {
    if (top == MAX - 1)
        cout << "\nStack is full";
    else
        stack[++top] = c;
}

char Infix::pop() {
    if (top == -1) {
        cout << "\nStack is empty";
        return -1;
    }
    return stack[top--];
}

int Infix::priority(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/' || c == '%') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

void Infix::convert() {
    char opr;

    while (*s) {
        if (*s == ' ' || *s == '\t') {
            s++;
            continue;
        }

        if (isalnum(*s)) {
            while (isalnum(*s)) {
                *t = *s;
                t++;
                s++;
            }
        } else if (*s == '(') {
            push(*s);
            s++;
        } else if (*s == ')') {
            while ((opr = pop()) != '(') {
                *t = opr;
                t++;
            }
            s++;
        } else {
            while (top != -1 && priority(stack[top]) >= priority(*s)) {
                *t = pop();
                t++;
            }
            push(*s);
            s++;
        }
    }

    while (top != -1) {
        *t = pop();
        t++;
    }

    *t = '\0'; // Null terminate
}

void Infix::show() {
    cout << target << endl;
}

int main() {
    char expr[MAX];
    Infix obj;

    cout << "Enter infix expression: ";
    cin.getline(expr, MAX);

    obj.setexpr(expr);
    obj.convert();

    cout << "Postfix expression: ";
    obj.show();

    return 0;
}
