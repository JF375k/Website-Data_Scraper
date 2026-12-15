#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// Function prototypes
void menu();
int downloadWebsite(string);
int scrapeWebsite(string);
void displaySavedInformation();

int main()
{
    int choice;
    int number;
    int total = 0;

    string url;
    string websites[20];

    ofstream outputFile;
    outputFile.open("website_data.csv");

    if (outputFile.fail())
    {
        cout << "Error opening file." << endl;
        return 1;
    }

    outputFile << "Website,Category,Information" << endl;
    outputFile.close();

    do
    {
        menu();
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input." << endl;
            return 1;
        }

        switch (choice)
        {
            case 1:
                cout << "Enter website URL: ";
                cin >> url;

                total = total + downloadWebsite(url);
                break;

            case 2:
                cout << "How many websites (1-20)? ";
                cin >> number;

                if (cin.fail())
                {
                    cout << "Invalid input." << endl;
                    return 1;
                }

                if (number < 1 || number > 20)
                {
                    cout << "Invalid number of websites." << endl;
                    break;
                }

                for (int i = 0; i < number; i++)
                {
                    cout << "Enter website " << i + 1
                         << " URL: ";

                    cin >> websites[i];
                }

                for (int i = 0; i < number; i++)
                {
                    total = total +
                            downloadWebsite(websites[i]);
                }

                break;

            case 3:
                displaySavedInformation();
                break;

            case 4:
                cout << "Total records collected: "
                     << total << endl;
                break;

            case 5:
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while (choice != 5);

    return 0;
}

// Display the menu
void menu()
{
    cout << "\n===== WEBSITE DATA SCRAPER =====" << endl;
    cout << "1. Scrape one website" << endl;
    cout << "2. Scrape multiple websites" << endl;
    cout << "3. Display saved information" << endl;
    cout << "4. Display total records" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
}

// Download HTML from a website
int downloadWebsite(string url)
{
    string command;

    if (url.find("https://") != 0 ||
        url.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyz"
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "0123456789:/._-?=&%#") != string::npos)
    {
        cout << "Invalid website URL." << endl;
        return 0;
    }

    command = "curl -fsL --proto '=https' "
              "--proto-redir '=https' --max-time 30 '"
              + url + "' -o website.html";

    if (system(command.c_str()) == 0)
    {
        cout << "\nDownload successful!" << endl;
        return scrapeWebsite(url);
    }
    else
    {
        cout << "Download failed." << endl;
        return 0;
    }
}

// Read and extract website information
int scrapeWebsite(string url)
{
    ifstream inputFile;
    ofstream outputFile;

    string line, tag, data;
    string category, closingTag;

    bool readingTag = false;
    bool readingData = false;
    bool readingName = false;
    bool skip = false;

    int count = 0;

    inputFile.open("website.html");
    outputFile.open("website_data.csv", ios::app);

    if (inputFile.fail() || outputFile.fail())
    {
        cout << "Error opening file." << endl;
        return 0;
    }

    cout << "\n===== WEBSITE INFORMATION =====" << endl;
    cout << "Website: " << url << endl;

    while (getline(inputFile, line))
    {
        for (char letter : line)
        {
            if (letter == '<')
            {
                tag = "";
                readingTag = true;
                readingName = true;
            }
            else if (letter == '>' && readingTag)
            {
                readingTag = false;

                if (tag == "script" || tag == "style")
                {
                    skip = true;
                }
                else if (tag == "/script" ||
                         tag == "/style")
                {
                    skip = false;
                }
                else if (!skip)
                {
                    if (tag == "title" ||
                        tag == "h1" ||
                        tag == "h2" ||
                        tag == "h3" ||
                        tag == "p")
                    {
                        data = "";
                        readingData = true;
                        closingTag = "/" + tag;

                        if (tag == "title")
                        {
                            category = "Title";
                        }
                        else if (tag == "p")
                        {
                            category = "Paragraph";
                        }
                        else
                        {
                            category = "Heading";
                        }
                    }
                    else if (readingData &&
                             tag == closingTag)
                    {
                        if (data.find_first_not_of(" \t\r\n")
                            != string::npos)
                        {
                            count++;

                            cout << count << ". "
                                 << category << ": "
                                 << data << endl;

                            outputFile << url << ","
                                       << category << ",\"";

                            for (char character : data)
                            {
                                if (character == '"')
                                {
                                    outputFile << "\"\"";
                                }
                                else
                                {
                                    outputFile << character;
                                }
                            }

                            outputFile << "\"" << endl;
                        }

                        readingData = false;
                        data = "";
                    }
                }
            }
            else if (readingTag)
            {
                if (letter == ' ' || letter == '\t')
                {
                    readingName = false;
                }
                else if (readingName)
                {
                    tag = tag + letter;
                }
            }
            else if (readingData && !skip)
            {
                data = data + letter;
            }
        }

        if (readingData && !readingTag && !skip)
        {
            data = data + " ";
        }
    }

    inputFile.close();
    outputFile.close();

    cout << "\n===== RESULTS =====" << endl;
    cout << "Records collected: " << count << endl;
    cout << "HTML saved to website.html" << endl;
    cout << "Data saved to website_data.csv" << endl;

    return count;
}

// Display information saved in the CSV file
void displaySavedInformation()
{
    ifstream inputFile;
    string line;

    inputFile.open("website_data.csv");

    if (inputFile.fail())
    {
        cout << "Error opening file." << endl;
        return;
    }

    cout << "\n===== SAVED INFORMATION =====" << endl;

    while (getline(inputFile, line))
    {
        cout << line << endl;
    }

    inputFile.close();
}