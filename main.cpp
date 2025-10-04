#include <iostream>
#include <string>
using namespace std;

string CompressText(string text) {
    bool onlySpace = true;
    for (int i = 0; i < text.length(); i++) {
        if (text[i] != ' ') {
            onlySpace = false;
            break;
        }
    }
    if (onlySpace) return text;

    string result;
    bool wasSpace = false;

    for (int i = 0; i < text.length(); i++) {
        if (text[i] == ' ') {
            if (!wasSpace) {
                result += ' ';
                wasSpace = true;
            }
        }
        else {
            result += text[i];
            wasSpace = false;
        }
    }


    while (!result.empty() && result.back() == ' ')
        result.pop_back();

    return result;
}
string deleteComments(const string& code) {
    string result2;
    bool InsideMultiComment = false;

    for (int i = 0; i < (int)code.length(); i++) {

        if (!InsideMultiComment && i + 1 < (int)code.length() && code[i] == '/' && code[i + 1] == '*') {
            InsideMultiComment = true;
            i++;
        }

        else if (InsideMultiComment && i + 1 < (int)code.length() && code[i] == '*' && code[i + 1] == '/') {
            InsideMultiComment = false;
            i++;
        }

        else if (!InsideMultiComment && i + 1 < (int)code.length() && code[i] == '/' && code[i + 1] == '/') {
            while (i < (int)code.length() && code[i] != '\n') i++;
        }

        else if (!InsideMultiComment) {
            result2 += code[i];
        }
    }

    return result2;
}

string Function(const string& line, const string& searchLine) {
    if (searchLine == "") return line;

    string result3;
    int l = line.length();
    int s = searchLine.length();

    for (int i = 0; i < l;) {
        bool concurrence = true;

        for (int j = 0; j < s; j++) {
            if (i + j >= l || line[i + j] != searchLine[j]) {
                concurrence = false;
                break;
            }
        }

        if (concurrence) {
            result3 += "(" + searchLine + ")";
            i += s;
        }
        else {
            result3 += line[i];
            i++;
        }
    }

    return result3;
}
#include <iostream>
#include <string>
using namespace std;

void SplitPath(const string& fullPath) {
    int lastSlash = -1;

    
    for (int i = 0; i < (int)fullPath.length(); i++) {
        if (fullPath[i] == '\\' || fullPath[i] == '/')
            lastSlash = i;
    }

   
    string pathOnly = "";
    if (lastSlash != -1)
        pathOnly = fullPath.substr(0, lastSlash);
    cout << "a) " << pathOnly << endl;

   
    string lastFolder = "";
    if (lastSlash != -1) {
        int prevSlash = -1;
        for (int i = 0; i < lastSlash; i++) {
            if (fullPath[i] == '\\' || fullPath[i] == '/')
                prevSlash = i;
        }
        lastFolder = fullPath.substr(prevSlash + 1, lastSlash - prevSlash - 1);
    }
    cout << "b) " << lastFolder << endl;

    
    string fileName = "";
    if (lastSlash != -1)
        fileName = fullPath.substr(lastSlash + 1);
    else
        fileName = fullPath;
    cout << "c) " << fileName << endl;
}


int main() {
    
    string s = "     Hello     world  !   ";
    cout << "(" << CompressText(s) << ")" << endl;

    string s2 = "int a = 5; // змінна a\n/* багаторядковий\nкоментар */\nint b = 10;";
    cout << deleteComments(s2) << endl;

    string s3 = "abaracadabra";
    string a = "ab";

    cout << Function(s3, a) << endl;


    string path = "C:\\Step\\C++lesson_03\\Docs\\Less03.docx";
    SplitPath(path);
    return 0;

}
