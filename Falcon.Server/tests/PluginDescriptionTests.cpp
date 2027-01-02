#include "Falcon/Plugin/PluginDescription.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
    fs::path file;

    void require(bool condition, const std::string &message) {
        if (!condition)
            throw std::runtime_error(message);
    }

    std::string load(const std::string &text, PluginDescription &out) {
        std::ofstream(file, std::ios::binary) << text;
        std::string error;
        return PluginDescription::load(file.string(), out, error) ? "" : error;
    }

    PluginDescription loads(const std::string &text) {
        PluginDescription description;
        const std::string error = load(text, description);
        require(error.empty(), text + " was refused: " + error);
        return description;
    }

    void refuses(const std::string &text, const std::string &expected) {
        PluginDescription description;
        const std::string error = load(text, description);
        require(error == expected, text + " gave <" + error + "> instead of <" + expected + ">");
    }

    void readsEveryField() {
        const PluginDescription full = loads(R"({"name": "My_Plugin-1", "version": "1.0", "main": "My", "runtime": "native",
                "description": "d\u00e9", "api-version": "1.2.3", "authors": ["A", "B"], "depend": ["C"],
                "softdepend": ["D"], "loadbefore": ["E"], "website": {"of": ["another tool"]}})");
        require(full.mName == "My_Plugin-1" && full.mVersion == "1.0" && full.mMain == "My" && full.mRuntime == "native"
                        && full.mDescription == "d\xC3\xA9" && full.mAuthors == std::vector<std::string>{"A", "B"}
                        && full.mDepend == std::vector<std::string>{"C"}
                        && full.mSoftDepend == std::vector<std::string>{"D"}
                        && full.mLoadBefore == std::vector<std::string>{"E"} && full.apiVersionText() == "1.2.3",
                "a field was not read");

        const PluginDescription small = loads(R"({"name":"a","version":"1","main":"b","api-version":"1"})");
        require(small.mRuntime == "native" && small.apiVersionText() == "1.0.0" && small.mAuthors.empty()
                        && small.mJar.empty(),
                "the values of a short plugin.json");
        require(loads(R"({"name":"a","version":"1","main":"b","api-version":"1.1","runtime":"java"})").mJar == "a.jar"
                        && loads(R"({"name":"a","version":"1","main":"b","api-version":"1.1","runtime":"java","jar":"c"})")
                                           .mJar == "c",
                "the jar of a Java plugin");
        require(loads(R"({"name":"a","version":"1","main":"b","runtime":"wasm"})").mApiMajor == 0,
                "a Wasm plugin needs no api-version");
    }

    // these have always started
    void keepsTheTolerance() {
        const PluginDescription odd = loads(R"({"name":"a","version":"1","main":"b","api-version":"1","authors":"Me",
                "depend":["B",5,"",null],"description":7,"runtime":null,"softdepend":{},"jar":[]})");
        require(odd.mAuthors.empty() && odd.mDepend == std::vector<std::string>{"B"} && odd.mDescription.empty()
                        && odd.mRuntime == "native" && odd.mSoftDepend.empty(),
                "an option of another type was not ignored");
    }

    void saysWhatIsWrong() {
        refuses("{\"name\": \"a\",\n \"version\" \"1\"}", "plugin.json:2: this is not valid JSON");
        refuses("[]", "plugin.json:1: expected keys with their values");
        refuses(R"({"version":"1","main":"b","api-version":"1"})", "plugin.json:1: name: missing");
        refuses("{\"name\":\"a\",\n\"version\":1,\"main\":\"b\"}",
                "plugin.json:2: version: expected a text, found the number 1: put it between quotes");
        refuses(R"({"name":"a b","version":"1","main":"b","api-version":"1"})", "invalid or missing name");
        refuses(R"({"name":"a","version":"","main":"b","api-version":"1"})", "missing version or main");
        refuses(R"({"name":"a","version":"1","main":"b"})", "invalid or missing api-version");
        refuses(R"({"name":"a","version":"1","main":"b","api-version":"1.x"})", "invalid or missing api-version");
        refuses(R"({"name":"a","version":"1","main":"b","api-version":1.2})", "invalid or missing api-version");
    }
}

int main() {
    file = fs::temp_directory_path() / "falcon-plugin-description.json";
    int result = 0;
    try {
        readsEveryField();
        keepsTheTolerance();
        saysWhatIsWrong();
        std::cout << "plugin description checks passed\n";
    } catch (const std::exception &error) {
        std::cout << "plugin description regression: " << error.what() << '\n';
        result = 1;
    }
    std::error_code ignored;
    fs::remove(file, ignored);
    return result;
}
