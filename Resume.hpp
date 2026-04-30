#ifndef RESUME_HPP
#define RESUME_HPP

#include <string>
#include <vector>

class Resume {
private:
    std::string name;
    std::string email;
    std::string phone;
    std::string education;
    std::string experience;
    std::vector<std::string> skills;

public:
    Resume() = default;
    Resume(const std::string& n, const std::string& e, const std::string& p, 
           const std::string& edu, const std::string& exp, const std::vector<std::string>& s);

    void setName(const std::string& n);
    void setEmail(const std::string& e);
    void setPhone(const std::string& p);
    void setEducation(const std::string& edu);
    void setExperience(const std::string& exp);
    void setSkills(const std::vector<std::string>& s);

    std::string getName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getEducation() const;
    std::string getExperience() const;
    std::vector<std::string> getSkills() const;

    void displaySimple() const;
    void displayProfessional() const;

    std::string serialize() const;
    bool deserialize(const std::string& data);
};

#endif
