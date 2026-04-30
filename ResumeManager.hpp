#ifndef RESUMEMANAGER_HPP
#define RESUMEMANAGER_HPP

#include "Resume.hpp"
#include <string>
#include <vector>

class ResumeManager {
private:
    std::string storageDirectory;

    void ensureDirectoryExists() const;
    std::string getFilePath(const std::string& name) const;

public:
    ResumeManager(const std::string& directory = "resumes");

    bool saveResume(const Resume& resume) const;
    bool loadResume(const std::string& name, Resume& resume) const;
    bool deleteResume(const std::string& name) const;
    
    std::vector<std::string> listResumes() const;
    bool resumeExists(const std::string& name) const;
};

#endif
