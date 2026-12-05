#include <iostream>
#include <cctype>
#include <string>
using namespace std;

class Stack
{
private:
    static const int size = 100;
    char items[size];
    int top;

    int precedence(char op)
    {
        if (op == '^')
            return 3;
        else if (op == '*' || op == '/' || op == '%')
            return 2;
        else if (op == '+' || op == '-')
            return 1;
        else
            return 0;
    }

public:
    Stack()
    {
        top = -1;
    }

    bool isEmpty()
    {
        return top < 0;
    }

    bool isFull()
    {
        return top == size - 1;
    }

    void push(char val)
    {
        if (isFull())
        {
            cout << "Stack Overflow\n";
            return;
        }
        items[++top] = val;
    }

    char pop()
    {
        if (isEmpty())
            return '\0';
        return items[top--];
    }

    char peek()
    {
        if (isEmpty())
            return '\0';
        return items[top];
    }

    string InfixToPostfix(const string &infix)
    {
        top = -1;
        string postfix = "";
        for (int i = 0; i < infix.length(); i++)
        {
            char c = infix[i];
            if (isalnum(c))
                postfix += c;
            else if (c == '(')
                push(c);
            else if (c == ')')
            {
                while (!isEmpty() && peek() != '(')
                    postfix += pop();
                pop();
            }
            else
            {
                while (!isEmpty() &&
                       (precedence(peek()) > precedence(c) ||
                        (precedence(peek()) == precedence(c) && c != '^')))
                    postfix += pop();

                push(c);
            }
        }
        while (!isEmpty())
            postfix += pop();

        return postfix;
    }
};

int main()
{
    Stack s;
    string infix;

    cout << "Enter infix: ";
    cin >> infix;

    cout << "Postfix: " << s.InfixToPostfix(infix) << endl;

    return 0;
}
