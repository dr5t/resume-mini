#include "Resume.hpp"
#include "ResumeManager.hpp"
#include "ConsoleUtils.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;
using namespace ConsoleUtils;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void printMenu() {
    cout << "\n";
    printGradient("=====================================\n", {NEON_PINK, NEON_CYAN, NEON_PURPLE});
    printNeon("       RESUME BUILDER IN C++       \n", NEON_YELLOW, true, 10);
    printGradient("=====================================\n", {NEON_PINK, NEON_CYAN, NEON_PURPLE});
    
    printNeon("1. Create New Resume\n", NEON_GREEN);
    printNeon("2. View Resume\n", NEON_CYAN);
    printNeon("3. Edit Resume\n", NEON_YELLOW);
    printNeon("4. Delete Resume\n", NEON_ORANGE);
    printNeon("5. Search Resume\n", NEON_PINK);
    printNeon("6. List All Resumes\n", NEON_PURPLE);
    printNeon("7. Exit\n", NEON_RED);
    
    printGradient("=====================================\n", {NEON_PINK, NEON_CYAN, NEON_PURPLE});
    printNeon("Enter your choice: ", NEON_CYAN, true, 20);
}

Resume createResumeFromInput(const string& name) {
    Resume r;
    r.setName(name);
    
    string input;
    printNeon("Enter Email: ", NEON_GREEN, true, 20);
    getline(cin, input);
    r.setEmail(input);
    
    printNeon("Enter Phone: ", NEON_GREEN, true, 20);
    getline(cin, input);
    r.setPhone(input);
    
    printNeon("Enter Education Summary: ", NEON_GREEN, true, 20);
    getline(cin, input);
    r.setEducation(input);
    
    printNeon("Enter Experience Summary: ", NEON_GREEN, true, 20);
    getline(cin, input);
    r.setExperience(input);
    
    printNeon("Enter Skills (one per line, type 'done' to finish):\n", NEON_PURPLE, true, 10);
    vector<string> skills;
    while (true) {
        printNeon("> ", NEON_PINK);
        getline(cin, input);
        if (input == "done" || input == "Done") {
            break;
        }
        if (!input.empty()) {
            skills.push_back(input);
        }
    }
    r.setSkills(skills);
    
    return r;
}

void viewResume(const Resume& r) {
    printNeon("\nSelect Template:\n", NEON_YELLOW, true, 20);
    printNeon("1. Simple Format\n", NEON_CYAN);
    printNeon("2. Professional Format\n", NEON_PINK);
    printNeon("Choice: ", NEON_YELLOW, true, 20);
    
    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        printNeon("Invalid input. Using Simple Format.\n", NEON_RED, true, 20);
        choice = 1;
    } else {
        cin.ignore();
    }
    
    if (choice == 2) {
        r.displayProfessional();
    } else {
        r.displaySimple();
    }
}

int main() {
    ResumeManager manager;
    int choice;
    string name;
    
    while (true) {
        clearScreen();
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            printNeon("Invalid input. Please enter a number.\n", NEON_RED, true, 20);
            this_thread::sleep_for(chrono::seconds(1));
            continue;
        }
        cin.ignore();
        
        clearScreen();
        
        switch (choice) {
            case 1: {
                printGradient("--- Create New Resume ---\n", {NEON_GREEN, NEON_CYAN});
                printNeon("Enter Full Name: ", NEON_GREEN, true, 20);
                getline(cin, name);
                
                if (manager.resumeExists(name)) {
                    printNeon("A resume for '" + name + "' already exists.\n", NEON_RED, true, 20);
                } else {
                    Resume r = createResumeFromInput(name);
                    if (manager.saveResume(r)) {
                        printNeon("Resume saved successfully!\n", NEON_GREEN, true, 20);
                    } else {
                        printNeon("Error: Could not save resume.\n", NEON_RED, true, 20);
                    }
                }
                break;
            }
            case 2: {
                printGradient("--- View Resume ---\n", {NEON_CYAN, NEON_PINK});
                printNeon("Enter Full Name: ", NEON_CYAN, true, 20);
                getline(cin, name);
                
                Resume r;
                if (manager.loadResume(name, r)) {
                    viewResume(r);
                } else {
                    printNeon("Resume for '" + name + "' not found.\n", NEON_RED, true, 20);
                }
                break;
            }
            case 3: {
                printGradient("--- Edit Resume ---\n", {NEON_YELLOW, NEON_ORANGE});
                printNeon("Enter Full Name: ", NEON_YELLOW, true, 20);
                getline(cin, name);
                
                Resume r;
                if (manager.loadResume(name, r)) {
                    printNeon("\nCurrent details:\n", NEON_CYAN, true, 20);
                    r.displaySimple();
                    
                    printNeon("\nEnter new details below.\n", NEON_YELLOW, true, 20);
                    Resume updated = createResumeFromInput(name);
                    if (manager.saveResume(updated)) {
                        printNeon("Resume updated successfully!\n", NEON_GREEN, true, 20);
                    } else {
                        printNeon("Error: Could not update resume.\n", NEON_RED, true, 20);
                    }
                } else {
                    printNeon("Resume for '" + name + "' not found.\n", NEON_RED, true, 20);
                }
                break;
            }
            case 4: {
                printGradient("--- Delete Resume ---\n", {NEON_ORANGE, NEON_RED});
                printNeon("Enter Full Name: ", NEON_ORANGE, true, 20);
                getline(cin, name);
                
                if (manager.deleteResume(name)) {
                    printNeon("Resume deleted successfully.\n", NEON_GREEN, true, 20);
                } else {
                    printNeon("Resume not found or could not be deleted.\n", NEON_RED, true, 20);
                }
                break;
            }
            case 5: {
                printGradient("--- Search Resume ---\n", {NEON_PINK, NEON_PURPLE});
                printNeon("Enter search query: ", NEON_PINK, true, 20);
                getline(cin, name);
                
                vector<string> allResumes = manager.listResumes();
                vector<string> results;
                
                string query = name;
                transform(query.begin(), query.end(), query.begin(), ::tolower);
                
                for (const auto& resName : allResumes) {
                    string lowerResName = resName;
                    transform(lowerResName.begin(), lowerResName.end(), lowerResName.begin(), ::tolower);
                    if (lowerResName.find(query) != string::npos) {
                        results.push_back(resName);
                    }
                }
                
                if (results.empty()) {
                    printNeon("No resumes found matching '" + name + "'.\n", NEON_RED, true, 20);
                } else {
                    printNeon("Found " + to_string(results.size()) + " match(es):\n", NEON_GREEN, true, 20);
                    for (const auto& res : results) {
                        printNeon("- " + res + "\n", NEON_CYAN, true, 10);
                    }
                }
                break;
            }
            case 6: {
                printGradient("--- All Saved Resumes ---\n", {NEON_PURPLE, NEON_PINK});
                vector<string> resumes = manager.listResumes();
                if (resumes.empty()) {
                    printNeon("No resumes found.\n", NEON_RED, true, 20);
                } else {
                    for (const auto& res : resumes) {
                        printNeon("- " + res + "\n", NEON_PURPLE, true, 10);
                    }
                }
                break;
            }
            case 7: {
                printNeon("Exiting Resume Builder. Goodbye!\n", NEON_RED, true, 30);
                return 0;
            }
            default: {
                printNeon("Invalid choice. Please try again.\n", NEON_RED, true, 20);
                break;
            }
        }
        printNeon("\nPress Enter to continue...", NEON_CYAN);
        cin.get();
    }
    
    return 0;
}
