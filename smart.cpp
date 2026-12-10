#include <string>
#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>

using namespace std;

//   عقدة شجرة البادئات 
struct TrieNode
{
    bool isEndOfWord; // هل العقده نهاية كلمه 
    TrieNode *children[256]; 

    TrieNode() // نعمل Node جديده
    {
        isEndOfWord = false; // العقده الجديده مش نهاية كلمة
        for (int i = 0; i < 256; i++) 
        {
            children[i] = nullptr; // بيخلي كل خانه بتشاور على لا شيء 
        }
    }
};


class KeywordTrie 
{
private:
    TrieNode *root; // الموشر الي بيشاور على بداية الشجره

public:
    KeywordTrie()
    {
        root = new TrieNode(); // create the first node of the trie 
    }

    
    void insert(string word)
    {
        TrieNode *current = root;
        for (char c : word)
        {
            char lowerC = tolower(c);
            if (current->children[(unsigned char)lowerC] == nullptr)
            {
                current->children[(unsigned char)lowerC] = new TrieNode();
            }
            current = current->children[(unsigned char)lowerC];
        }
        current->isEndOfWord = true; // العقده الحاليه نهلة كلمه
    }


    bool search(string word)
    {
        TrieNode *current = root;
        for (char c : word)
        {
            char lowerC = tolower(c);
            if (current->children[(unsigned char)lowerC] == nullptr)
            {
                return false;
            }
            current = current->children[(unsigned char)lowerC];
        }
        return current != nullptr && current->isEndOfWord; // لو الحرف موجود تتاكد انو اخر عقد نهاية كلمة
    }
};


class RedactionSystem 
{
private:
    KeywordTrie forbiddenDictionary; // بيخزن الكلمات الممنوعه 
    stack<string> historyStack; // بيخزن لنص قبل الفلتره عشان نعرف نرجعله
public:
    
    void addKeyword(string keyword)
    {
        forbiddenDictionary.insert(keyword); // تستقبل كلمه من المستخدم
        cout << "[SUCCESS] Keyword \"" << keyword << "\" added to the filter dictionary.\n";
    }

    
    void processText(string text) // الفلتر
    {
        historyStack.push(text); // نخزن النص في الستاك قبل التعديل 

        string processedText = ""; 
        string currentWord = "";

        for (size_t i = 0; i < text.length(); i++)
        {
            char c = text[i];
            if (isalpha(c)) // لو الحرف من حروف الابجدية
            {
                currentWord += c; // بيحط  الحروف  جنب بعض عشان يكون الكلمه 
            }
            else
            {
                if (!currentWord.empty()) 
                {
                    if (forbiddenDictionary.search(currentWord)) // بيدور في التري هل الكلمه الي اتكونت  ممنوعه
                    {
                        for (size_t j = 0; j < currentWord.length(); j++)
                            processedText += '*';
                    }
                    else
                    {
                        processedText += currentWord;
                    }
                    currentWord = ""; // بيصفر عشان يجمع كلمه جديده
                }
                processedText += c;
            }
        }

        if (!currentWord.empty()) 
        {
            if (forbiddenDictionary.search(currentWord))
            {
                for (size_t j = 0; j < currentWord.length(); j++)
                    processedText += '*';
            }
            else
            {
                processedText += currentWord;
            }
        }

        cout << "\n--- Filtered Text Result ---\n";
        cout << processedText << "\n----------------------------\n";
    }

    //   (Undo)Stack
    void undoRedaction()
    {
        if (historyStack.empty()) 
        {
            cout << "[WARNING] No previous history found to undo!\n";
            return;
        }
        string previousText = historyStack.top(); // اخر نص اتخزن
        historyStack.pop(); // وتحذقه 
        cout << "\n[UNDO SUCCESS] Restored previous text:\n";
        cout << previousText << "\n";  
    }
};

int main()
{
    RedactionSystem systemObj;
    int choice;
    string inputStr;

    // إضافة كلمات افتراضية للتجربة
    systemObj.addKeyword("spam");
    systemObj.addKeyword("badword");
    systemObj.addKeyword("fake");

    do
    {
        cout << "\n========================================\n";
        cout << "=== Smart Keyword Redaction System ===\n";
        cout << "========================================\n";
        cout << "1. Add New Forbidden Keyword\n";
        cout << "2. Process and Filter Text\n";
        cout << "3. Undo Last Redaction (Using Stack)\n";
        cout << "4. Exit\n";
        cout << "Choose an option (1-4): ";

        if (!(cin >> choice))
        {
            break; 
        }
        cin.ignore();
 
        switch (choice)
        {
        case 1:
            cout << "Enter keyword to forbid: ";
            getline(cin, inputStr);
            systemObj.addKeyword(inputStr);
            break;
        case 2:
            cout << "Enter text to scan and filter: ";
            getline(cin, inputStr);
            systemObj.processText(inputStr);
            break;
        case 3:
            systemObj.undoRedaction();
            break;
        case 4:
            cout << "Exiting program. Good luck with your project!\n";
            break;
        default:
            cout << "Invalid choice, please try again.\n";
        }

        cout << "\n----------------------------------------\n";
    } while (choice != 4);

    return 0;
}