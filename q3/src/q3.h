#ifndef Q3_HPP_INCLUDED
#define Q3_HPP_INCLUDED

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <map>
#include <iostream>
#include <algorithm>
#include <regex>
#include <vector>

namespace q3 {

class record {
public:

    record() = default;
    const std::string get_value(const std::string& attri_name) const {
        auto it = records_.find(attri_name);
        return it->second;

    }
    void set_value(const std::string& attri_name, const std::string& value) {
        // encode use something special?
        records_.insert_or_assign(attri_name, value);
    }

    bool has_attribute(const std::string& key) const noexcept{
        return records_.contains(key);
    }

    bool delete_attribute(const std::string& key) {
        return records_.erase(key);
    }
    // operator override
    std::size_t count() const {
        return records_.size();
    }

    friend std::ostream& operator<<(std::ostream& os, const record& rc) {
        auto encode = [](const std::string& text) {
            auto result = std::string{};
            // string 支持遍历
            for (char character : text) {
                if (character == '!' || character == '=') {
                    result.push_back('!');
                }
                result.push_back(character);
            }
            return result;
        };

        os << "{\n";
        for (const auto& [key, value] : rc.records_) {
            os << encode(key) << '=' << encode(value) << '\n';
        }
        os << "}\n";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, record& rc) {
        auto decode = [](const std::string& text) {
            auto result = std::string{};
            for (std::size_t i = 0; i < text.size(); ++i) {
                if (text[i] == '!' && i + 1 < text.size()) {
                    ++i;
                }
                result.push_back(text[i]);
            }
            return result;
        };

        auto line = std::string{};
        if (!std::getline(is, line)) {
            return is;
        }
        if (line != "{") {
            is.setstate(std::ios::failbit);
            return is;
        }

        while (std::getline(is, line)) {
            if (line == "}") {
                return is;
            }

            auto separator = std::string::npos;
            auto escaped = false;
            for (std::size_t i = 0; i < line.size(); ++i) {
                if (escaped) {
                    escaped = false;
                } else if (line[i] == '!') {
                    escaped = true;
                } else if (line[i] == '=') {
                    separator = i;
                    break;
                }
            }

            if (separator == std::string::npos) {
                is.setstate(std::ios::failbit);
                return is;
            }

            rc.set_value(decode(line.substr(0, separator)),
                         decode(line.substr(separator + 1)));
        }

        is.setstate(std::ios::failbit);
        return is;
    }


private:
    std::map<std::string, std::string> records_{};
};

class query {
public:
    auto virtual matches(record const& r) const -> bool {
        return true;
    }

};


class query_equals: public query {
public:
    query_equals(std::string attr, std::string value)
    :attr_{attr}
    , value_{value}
    {}

    auto matches(record const& r) const -> bool override {
        if (!r.has_attribute(attr_)) {return false;}
        return r.get_value(attr_) == value_;
    }

private:
    std::string attr_{};
    std::string value_{};

};


class query_less_than: public query {
public:
   query_less_than(std::string attr, std::string value)
    :attr_{attr}
    , value_{value}
    {}

    auto matches(record const& r) const -> bool override {
        if (!r.has_attribute(attr_)) {return false;}
        return r.get_value(attr_) < value_;
    }

private:
    std::string attr_{};
    std::string value_{};
};


class query_greater_than: public query {
public:
    query_greater_than(std::string attr, std::string value)
    :attr_{attr}
    , value_{value}
    {}

    auto matches(record const& r) const -> bool override {
        if (!r.has_attribute(attr_)) {return false;}
        return r.get_value(attr_) > value_;
    }

private:
    std::string attr_{};
    std::string value_{};

};


class query_starts_with: public query {
public:
    query_starts_with(std::string attr, std::string value)
    :attr_{attr}
    , value_{value}
    {}

    auto matches(record const& r) const -> bool override {
        if (!r.has_attribute(attr_)) {return false;}
        return r.get_value(attr_).starts_with(value_);
    }

private:
    std::string attr_{};
    std::string value_{};

};

class query_and: public query {
public:
    query_and(const query& q1, const query& q2)// no ref?
    : q1_{q1}// 不可以用引用
    , q2_{q2}
    {}
    auto matches(record const& r) const -> bool override {
        return q1_.matches(r) && q2_.matches(r);
    }

private:
    const query& q1_;
    const query& q2_;
};

class query_or: public query {
public:
    query_or(const query& q1, const query& q2)// no ref?
    : q1_{q1}// 不可以用引用
    , q2_{q2}
    {}
    auto matches(record const& r) const -> bool override {
        return q1_.matches(r) || q2_.matches(r);
    }

private:
    const query& q1_;// ref 和pointer都可以存
    const query& q2_;
};


class query_not: public query {
public:
   query_not(const query& q1)// no ref?
    : q1_{q1}
    {}
    auto matches(record const& r) const -> bool override {
        return !q1_.matches(r);
    }

private:
    const query& q1_;
};



class database {
public:
    database() = default;
    void insert(const record& rc) {
        data_.push_back(rc);
    }
    const std::size_t count() const {
        return data_.size();
    }

    std::size_t delete_matching(const query& q) {
        std::size_t result = 0;
        for (auto i = data_.begin(); i != data_.end();) {
            if (q.matches(*i)) {
                i = data_.erase(i);
                ++result;
            } else {
                ++i;
            }
        }
        return result;
    }
    database select(const query& q) {
        auto result = database();
        for (auto &r: data_) {// const
            if (q.matches(r)) {
                result.insert(r);
            }
        }
        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const database& db) {
        for (const auto& rc: db.data_){
            os << rc;
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, database& db) {
        std::string token = {};
        auto rc = record();
        while(is >> rc){
            db.insert(rc);
        }
        return is;
    }



private:
std::vector<record> data_{};

};

} // namespace q3


#endif // Q3_HPP_INCLUDED
