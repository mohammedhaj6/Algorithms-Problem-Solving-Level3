#include <iostream>
#include <string>
#include <cctype>

using namespace std;


string removeAllPunctuationsFromString(string text) {

    string newText = "";
    for (int i = 0;i<text.length();i++) {
        if (!ispunct(text[i])) {

            newText += text[i];
            
        }

     }
    return newText;
}




int main()
{
    string text ="Welcome to Jordan, Jordan is a nice country; it's amazing.";

    cout << "Original String:\n" << text;
    cout << "\n\nPauncuations Removed:\n" << removeAllPunctuationsFromString(text) <<endl;

}

