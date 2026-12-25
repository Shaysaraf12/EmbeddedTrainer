#include <string>
#include <stack>

// True if every bracket in s is closed, in the right order and by the right kind
bool is_balanced(const std::string& s)
{
    std::stack<char> open;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            open.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            char want = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (open.empty() || open.top() != want)
                return false;
            open.pop();
        }
    }
    return open.empty();
}
