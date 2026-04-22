#include <iostream>
#include <cstring>
#include <cassert>

using namespace std;

class myString {
private:
    size_t _length = 0;
    size_t _capacity = 16;
    char* _text = nullptr;

    void setText(const char* text) {
        if (!text) {
            _text = new char[_capacity];
            _text[0] = '\0';
            return;
        }
        _length = strlen(text);
        _capacity = _length + 1;
        _text = new char[_capacity];
        strcpy(_text, text);
    }

public:
    myString() {
        _text = new char[_capacity];
        _text[0] = '\0';
    }

    myString(const char* text) {
        setText(text);
    }

    myString(const myString& other) {
        _length = other._length;
        _capacity = other._capacity;
        _text = new char[_capacity];
        strcpy(_text, other._text);
    }

    myString(const size_t count, const char ch) {
        _length = count;
        _capacity = count + 1;
        _text = new char[_capacity];
        for (size_t i = 0; i < count; i++) _text[i] = ch;
        _text[count] = '\0';
    }

    myString(int num) {
        char buf[50];
        sprintf(buf, "%d", num);
        setText(buf);
    }

    ~myString() {
        delete[] _text;
    }

    myString& operator=(const myString& other) {
        if (this != &other) {
            delete[] _text;
            _length = other._length;
            _capacity = other._capacity;
            _text = new char[_capacity];
            strcpy(_text, other._text);
        }
        return *this;
    }

    char& at(size_t index) {
        assert(index < _length);
        return _text[index];
    }

    size_t size() const {
        return _length;
    }

    myString append(const char* text) {
        size_t add = strlen(text);
        size_t newLen = _length + add;
        if (newLen + 1 > _capacity) {
            char* newText = new char[newLen + 1];
            strcpy(newText, _text);
            delete[] _text;
            _text = newText;
            _capacity = newLen + 1;
        }
        strcpy(_text + _length, text);
        _length = newLen;
        return *this;
    }

    int compare(const myString right) {
        int r = strcmp(_text, right._text);
        if (r < 0) return -1;
        if (r > 0) return 1;
        return 0;
    }

    bool empty() const {
        return _length == 0;
    }

    const char* print() const {
        return _text;
    }
};

int main() {
    myString a("Hello");
    myString b(5, 'x');
    a.append(" World");
    cout << a.print() << endl;
    cout << b.print() << endl;
    cout << a.compare(b) << endl;
}