#include <iostream>
#include <string>


using namespace std;


string readStringFromUser() {

    string text;
    cout << "Please Enter Your String ?\n\n";
    getline(cin, text);

    return text;
}

  string  trimLeft(string text) {

      for (int i = 0; i < text.length(); i++) {

          if (text[i] != ' ') {

              return text.substr(i);

          }

      }
      return"";
}

string trimRight(string text) {
    for (int i = text.length()-1; i >= 0; i--) {

        if (text[i] != ' ') {
            return text.substr(0, i + 1);
        }

    }
    return"";
}
string trim(string text) {
    return (trimLeft(trimRight(text)));
}
int main()
{
    string text = readStringFromUser();
    cout << "\nString = " << text;
    cout << "\n\nTrim Left = " << trimLeft(text)<<endl;
    cout << "\n\nTrim Right = " << trimRight(text) << endl;
    cout << "\nTrim = " << trim(text)<<endl;
   
}

