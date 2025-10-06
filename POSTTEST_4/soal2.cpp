#include <iostream>
#include <string>
using namespace std;

struct Node {
    char data;
    Node* next;
};


void push(Node*& top, char c) {
    Node* newNode = new Node;
    newNode->data = c;
    newNode->next = top;
    top = newNode;
}


char pop(Node*& top) {
    if (top == nullptr) return '\0'; 
    Node* temp = top;
    char popped = temp->data;
    top = top->next;
    delete temp;
    return popped;
}


bool isEmpty(Node* top) {
    return (top == nullptr);
}


bool areBracketsBalanced(string expr) {
    Node* stackTop = nullptr;

    for (char c : expr) {

        if (c == '(' || c == '{' || c == '[') {
            push(stackTop, c);
        }

        else if (c == ')' || c == '}' || c == ']') {
            if (isEmpty(stackTop)) return false; 
            char topChar = pop(stackTop);

            if ((c == ')' && topChar != '(') ||
                (c == '}' && topChar != '{') ||
                (c == ']' && topChar != '[')) {
                return false;
            }
        }
    }


    return isEmpty(stackTop);
}

int main() {
    string expr1 = "{[()]}";
    cout << expr1 << " -> " 
        << (areBracketsBalanced(expr1) ? "Seimbang" : "Tidak Seimbang") << endl;

    string expr2 = "{[(])}";
    cout << expr2 << " -> " 
        << (areBracketsBalanced(expr2) ? "Seimbang" : "Tidak Seimbang") << endl;


    string expr3 = "((()))";
    cout << expr3 << " -> " 
        << (areBracketsBalanced(expr3) ? "Seimbang" : "Tidak Seimbang") << endl;

    string expr4 = "([)]";
    cout << expr4 << " -> " 
        << (areBracketsBalanced(expr4) ? "Seimbang" : "Tidak Seimbang") << endl;

    return 0;
}
