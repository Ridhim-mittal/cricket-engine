#include "dictionary.h"
#include "binary_io.h"

uint16_t Dictionary::encode(const string& name) {
    auto it = codes.find(name);
    if (it != codes.end()) {
        return it->second;
    }

    if (names.size() >= 65536) {
        throw runtime_error("Dictionary is full");
    }

    uint16_t code = names.size();
    names.push_back(name);
    codes.emplace(name, code);
    return code;
}

int Dictionary::find(const string& name) const {
    auto it = codes.find(name);
    if (it == codes.end()) {
        return -1;
    }
    return it->second;
}

const string& Dictionary::decode(uint16_t code) const {
    return names.at(code);
}

int Dictionary::size() const {
    return names.size();
}

void Dictionary::save(ofstream& out) const {
    writeNames(out, names);
}

void Dictionary::load(ifstream& in) {
    readNames(in, names);
    codes.clear();
    for (size_t i = 0; i < names.size(); i++) {
        codes[names[i]] = i;
    }
}