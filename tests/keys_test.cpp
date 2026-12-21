#include "keys.hpp"

#include <iostream>

int failures = 0;

void check(const std::string &what, bool ok) {
    std::cout << (ok ? "ok   " : "FAIL ") << what << "\n";
    failures += !ok;
}

int main() {
    check("letters and digits", keys::code_of("w") == 87 && keys::code_of("W") == 87 && keys::code_of("7") == 55);
    check("names", keys::code_of("Space") == 32 && keys::code_of("LEFT") == 37 && keys::code_of("F12") == 123
        && keys::code_of("num 0") == 96 && keys::code_of("left click") == 1);
    check("unknown names", keys::code_of("foo") == -1 && keys::code_of("") == -1 && keys::code_of("F99") == -1);

    Json::Value list(Json::arrayValue);
    list.append("w");
    list.append(65);
    check("a list with names and codes", keys::to_codes(list).empty() && list[0].asInt() == 87 && list[1].asInt() == 65);
    for (Json::Value wrong : {Json::Value("foo"), Json::Value(-1), Json::Value(256), Json::Value(true), Json::Value()}) {
        Json::Value one(Json::arrayValue);
        one.append(wrong);
        check("refuses " + wrong.toStyledString().substr(0, 5), !keys::to_codes(one).empty());
    }

    keys::Order order(3);
    check("nothing is held", order.current() == -1);
    order.set(0, true);
    order.set(1, true);
    order.set(0, true);
    check("the last key counts", order.current() == 1);
    order.set(1, false);
    check("then the one that is still held", order.current() == 0);
    order.set(0, false);
    check("nothing is held again", order.current() == -1);
    check("no keys at all", keys::Order(0).current() == -1);
    return failures != 0;
}
