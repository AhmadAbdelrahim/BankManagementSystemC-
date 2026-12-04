#pragma once

#include <chrono>
#include <future>
#include <iostream>
#include <string>

using namespace std;

class clsPasswordField
{
private:
    const string placeholder;
    const int precedings;
    const int trailers;

    void refreshPlaceholder() {
        for (int i = 0; i != precedings; ++i) {
            cout << '\b';
        }
        cout << placeholder;
        for (int i = 0; i != trailers; ++i) {
            cout << '\b';
        }
        cout << std::flush;
    }

public:
    clsPasswordField(const string& placeholder, int precedingLength, int trailingLength)
        : placeholder(placeholder), precedings(precedingLength), trailers(trailingLength) {}

    string getline() 
    {
        future<string> listener = async([]() {string answer; getline(cin, answer);  return answer; });

        for (int i = 0; i != precedings; ++i) 
        {
            cout << placeholder[i];
        }
        cout << flush;
        while (listener.wait_for(chrono::milliseconds(10))
            != future_status::ready) {
            refreshPlaceholder();
        }
        return listener.get();
    }
};

