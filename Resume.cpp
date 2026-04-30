#include "Resume.hpp"
#include "ConsoleUtils.hpp"
#include <iostream>
#include <sstream>

using namespace std;
using namespace ConsoleUtils;

Resume::Resume(const string& n, const string& e, const string& p, 
               const string& edu, const string& exp, const vector<string>& s)
    : name(n), email(e), phone(p), education(edu), experience(exp), skills(s) {}

void Resume::setName(const string& n) { name = n; }
void Resume::setEmail(const string& e) { email = e; }
void Resume::setPhone(const string& p) { phone = p; }
void Resume::setEducation(const string& edu) { education = edu; }
void Resume::setExperience(const string& exp) { experience = exp; }
void Resume::setSkills(const vector<string>& s) { skills = s; }

string Resume::getName() const { return name; }
string Resume::getEmail() const { return email; }
string Resume::getPhone() const { return phone; }
string Resume::getEducation() const { return education; }
string Resume::getExperience() const { return experience; }
vector<string> Resume::getSkills() const { return skills; }

void Resume::displaySimple() const {
    cout << "\n";
    printGradient("=== " + name + " ===\n", {NEON_CYAN, NEON_PINK});
    printNeon("Email: ", NEON_GREEN); cout << email << endl;
    printNeon("Phone: ", NEON_GREEN); cout << phone << endl;
    
    printNeon("\n--- Education ---\n", NEON_YELLOW);
    cout << education << endl;
    
    printNeon("\n--- Experience ---\n", NEON_YELLOW);
    cout << experience << endl;
    
    printNeon("\n--- Skills ---\n", NEON_PURPLE);
    for (const auto& skill : skills) {
        printNeon("- ", NEON_PINK); cout << skill << endl;
    }
    printGradient("===================\n", {NEON_CYAN, NEON_PINK});
}

void Resume::displayProfessional() const {
    string borderLine(50, '*');
    cout << "\n";
    printGradient(borderLine + "\n", {NEON_PINK, NEON_CYAN, NEON_PURPLE});
    printNeon("                  R E S U M E                  \n", NEON_YELLOW, true, 5);
    printGradient(borderLine + "\n", {NEON_PINK, NEON_CYAN, NEON_PURPLE});
    
    printNeon("\n[ PERSONAL INFORMATION ]\n", NEON_CYAN, true, 10);
    printNeon("  Name  : ", NEON_PINK); cout << name << "\n";
    printNeon("  Email : ", NEON_PINK); cout << email << "\n";
    printNeon("  Phone : ", NEON_PINK); cout << phone << "\n";

    printNeon("\n[ EDUCATION ]\n", NEON_CYAN, true, 10);
    cout << "  " << education << "\n";

    printNeon("\n[ EXPERIENCE ]\n", NEON_CYAN, true, 10);
    cout << "  " << experience << "\n";

    printNeon("\n[ SKILLS ]\n", NEON_CYAN, true, 10);
    for (size_t i = 0; i < skills.size(); ++i) {
        printNeon("  " + to_string(i + 1) + ". ", NEON_PURPLE); cout << skills[i] << "\n";
    }

    cout << "\n";
    printGradient(borderLine + "\n", {NEON_PINK, NEON_CYAN, NEON_PURPLE});
    cout << endl;
}

string Resume::serialize() const {
    stringstream ss;
    ss << name << "\n"
       << email << "\n"
       << phone << "\n"
       << education << "\n"
       << experience << "\n"
       << skills.size() << "\n";
    
    for (const auto& skill : skills) {
        ss << skill << "\n";
    }
    return ss.str();
}

bool Resume::deserialize(const string& data) {
    stringstream ss(data);
    string line;
    
    if (!getline(ss, name)) return false;
    if (!getline(ss, email)) return false;
    if (!getline(ss, phone)) return false;
    if (!getline(ss, education)) return false;
    if (!getline(ss, experience)) return false;
    
    string numSkillsStr;
    if (!getline(ss, numSkillsStr)) return false;
    
    int numSkills;
    try {
        numSkills = stoi(numSkillsStr);
    } catch (...) {
        return false;
    }
    
    skills.clear();
    for (int i = 0; i < numSkills; ++i) {
        if (!getline(ss, line)) return false;
        skills.push_back(line);
    }
    
    return true;
}
