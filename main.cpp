#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <vector>
#include <string>
#include "trie.h"

using namespace std;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Trie trie;

    // Load words
    string path = (app.applicationDirPath() + "/words.txt").toStdString();

    if (!trie.loadWords(path))
    {
        QMessageBox::critical(nullptr, "Error", "Cannot open words.txt");
        return 1;
    }

    // Create window
    QWidget window;
    window.setWindowTitle("Hangman Word Suggestor");
    window.resize(400, 430);

    // Create controls
    QLabel label("Pattern Search");
    QLineEdit input;
    QPushButton search("Search");
    QPushButton clear("Clear");
    QTextEdit display;
    display.setReadOnly(true);

    // Arrange controls
    QVBoxLayout layout(&window);
    QHBoxLayout buttons;

    buttons.addWidget(&search);
    buttons.addWidget(&clear);

    layout.addWidget(&label);
    layout.addWidget(&input);
    layout.addLayout(&buttons);
    layout.addWidget(&display);

    // Search button
    QObject::connect(&search, &QPushButton::clicked, [&]()
                     {
                         display.clear();

                         string pattern = input.text().toStdString();
                         vector<string> results = trie.patternSearch(pattern);

                         if (results.empty()) display.append("No matching words found.");

                         for (int i = 0; i < results.size(); i++)
                             display.append(QString::fromStdString(results[i]));
                     });

    // Clear button
    QObject::connect(&clear, &QPushButton::clicked, [&]()
                     {
                         input.clear();
                         display.clear();
                         input.setFocus();
                     });

    window.show();
    return app.exec();
}