#include <string>

// Return a greeting for name, such as "Hello, Dana!"
const std::string& make_greeting(const std::string& name)
{
    std::string text = "Hello, " + name + "!";
    return text;
}
