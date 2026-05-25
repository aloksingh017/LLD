#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class DocumentEditor
{
private:
    vector<string> documentElements;
    string renderedDocuemnt;

public:
    void addText(string text)
    {
        documentElements.push_back(text);
    }
    void addImage(string imagePath)
    {
        documentElements.push_back(imagePath);
    }

    string renderDocument()
    {
        if (renderedDocuemnt.empty())
        {
            string result;
            for (auto element : documentElements)
            {
                if (element.size() > 4 && (element.substr(element.size() - 4) == ".jpg" ||
                                           element.substr(element.size() - 4) == ".png"))
                {
                    result += "[Image: " + element + "]" + "\n";
                }
                else
                {
                    result += element + "\n";
                }
            }
            renderedDocuemnt = result;
        }
        return renderedDocuemnt;
    }
    void saveToFile()
    {
        ofstream file("document.txt");
        if (file.is_open())
        {
            file << renderDocument();
            file.close();
            cout << "Document saved to file successfully." << endl;
        }
        else
        {
            cout << "Error opening file!" << endl;
        }
    }
};

int main()
{
    DocumentEditor editor;
    editor.addImage("image1.jpg");
    editor.addText("This document contains text and images.");
    editor.addText("End of document.");

    editor.renderDocument();

    editor.saveToFile();

    return 0;
}