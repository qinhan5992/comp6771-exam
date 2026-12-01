#include "q2.h"

#include <fstream>
#include <stdexcept>


namespace {
    auto print = [](std::ostream& output, q2::value const& number) {
        std::visit(
            [&output](auto const& v) {
                output << v;
            },
            number
        );
    };

};

namespace q2 {



void calculator::run(std::istream& input, std::ostream& output) {
    // TODO: Read tokens until EOF and pass each token to process_token.
    auto result = std::vector<std::string>{};
    auto prefix = std::string{};
    while (input >> prefix) {
       process_token(prefix, input, output);
    }
}

void calculator::run_file(std::string const& filename, std::ostream& output) {
    auto input = std::ifstream{filename};
    if (!input) {
        throw std::runtime_error{"could not open input file: " + filename};
    }
    run(input, output);
}

std::vector<value> const& calculator::stack() const noexcept {
    return stack_;
}

void calculator::process_token(std::string const& token,
                               std::istream& input,
                               std::ostream& output) {
    // TODO: Decide whether token is a number or command, then dispatch it.
    // Hint: repeat needs access to input because it must collect tokens through
    // the matching endrepeat before executing them.
    if (token == "add") {
        calculator::add(output);
    } else if (token == "sub") {
        calculator::subtract(output);
    }
    else if (token == "mult") {
        calculator::multiply(output);
    }else if (token == "div") {
        calculator::divide(output);
    }else if (token == "sqrt") {
        calculator::square_root(output);
    } else if (token == "pop") {
        calculator::pop();
    } else if (token == "reverse") {
        calculator::reverse();
    }else if (token == "repeat") {
        calculator::repeat(input, output);
    } else {
        calculator::push_number(token);
    }
}

void calculator::push_number(std::string const& token) {
    // TODO: A token containing '.' is a double; otherwise it is an int.
    if (token.find('.') != std::string::npos) {
        stack_.push_back(std::stod(token));
    } else {
        stack_.push_back(std::stoi(token));
    }
}

void calculator::add(std::ostream& output) {
    // TODO: Pop x first, then y; calculate x + y; print and push the result.
    auto x = stack_.back();
    stack_.pop_back();



    auto y = stack_.back();
    stack_.pop_back();
    // auto result = x + y;
    print(output, x);
    output << " + ";
    print(output, y);
    output << " = ";


    std::visit(
        [&output, this](auto const& v1, auto const& v2) {
            auto result = v1 + v2;
            output << result;
            stack_.push_back(result);
        },
        x,
        y
    );

    //print_add();
    output << '\n';

    //stack_.push_back(result);

}

void calculator::subtract(std::ostream& output) {
    // TODO: Pop x first, then y; calculate x - y; print and push the result.
    auto x = stack_.back();
    stack_.pop_back();
    auto y = stack_.back();
    stack_.pop_back();
    // auto result = x + y;
    print(output, x);
    output << " - ";
    print(output, y);
    output << " = ";


    std::visit(
        [&output, this](auto const& v1, auto const& v2) {
            auto result = v1 - v2;
            output << result;
            stack_.push_back(result);
        },
        x,
        y
    );

    //print_add();
    output << '\n';
}

void calculator::multiply(std::ostream& output) {
    // TODO: Pop x first, then y; calculate x * y; print and push the result.
     auto x = stack_.back();
    stack_.pop_back();

    auto y = stack_.back();
    stack_.pop_back();
    // auto result = x + y;
    print(output, x);
    output << " * ";
    print(output, y);
    output << " = ";


    std::visit(
        [&output, this](auto const& v1, auto const& v2) {
            auto result = v1 * v2;
            output << result;
            stack_.push_back(result);
        },
        x,
        y
    );

    output << '\n';
}

void calculator::divide(std::ostream& output) {
     auto x = stack_.back();
    stack_.pop_back();



    auto y = stack_.back();
    stack_.pop_back();
    // auto result = x + y;
    print(output, x);
    output << " / ";
    print(output, y);
    output << " = ";


    std::visit(
        [&output, this](auto const& v1, auto const& v2) {
            auto result = v1 / v2;
            output << result;
            stack_.push_back(result);
        },
        x,
        y
    );

    //print_add();
    output << '\n';
}

void calculator::square_root(std::ostream& output) {
    // TODO: Pop the top value, calculate sqrt, and always push a double.

    output << "sqrt ";
    auto x = stack_.back();
    //stack_.erase(stack_.begin());
    stack_.pop_back();

    // auto result = x + y;
    print(output, x);
    output << " + ";
    std::visit(
        [&output, this](auto const& v1) {
            auto result = v1;
            output << std::sqrt(result);
            stack_.push_back(result);
        },
        x
    );

    //print_add();
    output << '\n';
}

void calculator::pop() {
    // TODO: Remove the top value.
    stack_.pop_back();
}

void calculator::reverse() {
    // TODO: Pop the non-negative integer n and reverse the next n stack values.
    auto n = std::get<int>(stack_.back());
    stack_.pop_back();
    std::reverse(stack_.end() - n, stack_.end());
}

void calculator::repeat(std::istream& input, std::ostream& output) {
    // TODO: Pop n, collect tokens through endrepeat without acting on them, then
    // execute that collected sequence n times.
    std::string token = {};
    std::vector<std::string> repeat_token = {};
    auto n = std::get<int>(stack_.back());
    stack_.pop_back();
    while (input >> token) {
        if (token == "endrepeat") {// read this asw
            break;
        }
        repeat_token.push_back(token);
    }
    for (auto i = 0u; i < n; ++i) {
        for (auto token: repeat_token) {
            q2::calculator::process_token(token, input, output);
        }
    }
    return;
}

} // namespace q2
