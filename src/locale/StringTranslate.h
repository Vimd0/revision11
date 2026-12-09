#pragma once

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine
{

class StringTranslate
{
public:
    static StringTranslate* getInstance();

    static void setResourceRoot(const std::string& root);
    static void setResourceRoots(const std::vector<std::string>& roots);
    static const std::vector<std::string>& resourceRoots();

    static std::string formatString(const std::string& format, const std::vector<std::string>& args);

    const std::map<std::string, std::string>& func_44022_b();
    void func_44023_a(const std::string& var1);
    const std::string& func_44024_c();
    bool func_46110_d();

    std::string translateKey(const std::string& key);
    std::string translateKeyFormat(const std::string& key, const std::vector<std::string>& aobj);
    std::string translateNamedKey(const std::string& key);

    bool canTranslateKey(const std::string& key);

    static bool func_46109_d(const std::string& s);

    static std::string resourcePath(const std::string& resource);

    static std::vector<std::string> resourceSearchDirs(const std::string& subdir);

    static bool loadJsonStringList(const std::string& path, std::vector<std::string>& list);

private:
    StringTranslate();

    void func_44021_d();
    void func_44025_a(std::map<std::string, std::string>& table, const std::string& lang);

    static std::vector<std::string> resourceRootList;

    std::map<std::string, std::string> translateTable;
    std::map<std::string, std::string> field_44027_c;
    std::string field_44026_d;
    bool field_46111_e;
};

} // namespace RevisionEngine
