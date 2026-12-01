#ifndef Q2_HPP_INCLUDED
#define Q2_HPP_INCLUDED

#include <iosfwd>
#include <string>
#include <variant>
#include <vector>

namespace q2 {

// A value is kept as an int until an operation requires a double.
using value = std::variant<int, double>;

class calculator {
public:
    // Read whitespace-separated tokens from input and write command output to output.
    void run(std::istream& input, std::ostream& output);

    // Convenience overload for the file-based interface required by the question.
    void run_file(std::string const& filename, std::ostream& output);

    // Exposed so tests can check commands such as pop, reverse, and repeat that may
    // not print anything. The first element is the bottom of the stack.
    [[nodiscard]] std::vector<value> const& stack() const noexcept;

private:
    std::vector<value> stack_;

    void process_token(std::string const& token, std::istream& input, std::ostream& output);
    void push_number(std::string const& token);
    void add(std::ostream& output);
    void subtract(std::ostream& output);
    void multiply(std::ostream& output);
    void divide(std::ostream& output);
    void square_root(std::ostream& output);
    void pop();
    void reverse();
    void repeat(std::istream& input, std::ostream& output);
};

} // namespace q2

#endif // Q2_HPP_INCLUDED
