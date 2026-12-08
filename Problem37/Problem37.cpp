#include <iostream>
#include <string>
#include<vector>


using namespace std;


string readStringFromUser() {

    string text;
    cout << "Please Enter Your String ?\n\n";
    getline(cin, text);

    return text;
}

vector<string> split(string text,char specialChar) {
    string word = "";
    
    vector<string> vWord;

   

    for (int i = 0; i < text.length();i++) {

        if (text[i]!= specialChar) {
            word+= text[i];
        }
        else {
            
            vWord.push_back(word);
            word = "";
           
        }

    }
    if (word!="") {
        vWord.push_back(word);
   

    }

    return vWord;
}



int main()
{
    vector<string> vText;

    string text = readStringFromUser();

    vText = split(text, ' ');
    cout << "\nTokens = " << vText.size() << endl<<endl;

    for (string& s : vText) {
        cout << s <<endl;
    }

     

}

