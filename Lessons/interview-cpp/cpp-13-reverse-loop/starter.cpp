#include <vector>
#include <cstddef>

// Return the elements of v in reverse order
std::vector<int> reversed(const std::vector<int>& v)
{
    std::vector<int> out;
    for (size_t i = v.size() - 1; i >= 0; i--)
        out.push_back(v[i]);
    return out;
}
