#include <string>

// Return a greeting for name, such as "Hello, Dana!"
std::string make_greeting(const std::string& name)
{
    std::string text = "Hello, " + name + "!";
    return text;
}
