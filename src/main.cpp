#include <iostream>
#include <filesystem>
#include <exception>


#include "core/FileVaultEngine.h"

#include <iostream>
#include <string>

using namespace std;

int main()
{
    FileVaultEngine engine;

    cout << "===== FileVault Search Engine =====\n\n";

    // Get directory from user
    string directory;

    cout << "Enter directory to index: ";
    getline(cin, directory);

    try
    {
        cout << "\nScanning directory...\n";

        engine.indexDirectory(directory);

        cout << "Indexing completed!\n";

        // Search loop
        while (true)
        {
            string word;

            cout << "\nEnter word to search (type exit to quit): ";
            getline(cin, word);

            if (word == "exit")
                break;

            auto results = engine.search(word);

            cout << "\nSearch Results:\n";

            if (results.empty())
            {
                cout << "No matching files found.\n";
                continue;
            }

            for (const auto& file : results)
            {
                cout << "- " << file.getFileName()
                    << " (" << file.getFilePath().string()
                    << ")\n";
            }

            cout << "\nTotal results: " << results.size() << '\n';
        }
    }
    catch (const exception& ex)
    {
        cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    cout << "\nExiting FileVault. Goodbye!\n";

    return 0;
}
