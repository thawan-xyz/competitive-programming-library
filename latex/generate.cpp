// Generate: prints notebook.tex with a section for each folder of the library and a bar for each file
// Use: ./generate "title" > notebook.tex | run from latex/, a .tex comes before the code with the same name
#include <bits/stdc++.h>
using namespace std;
namespace fs = filesystem;

const fs::path root = "..";
const string hash_script = "../tools/hash.py";

struct file {
    string name, folder;
    fs::path path;
};

string escape(const string &s) {
    string res;
    for (char c : s) {
        if (c == '\\') res += "\\textbackslash{}";
        else if (c == '^' or c == '~') res += string("\\") + c + "{}";
        else if (string("&%$#_{}").find(c) != string::npos) res += string("\\") + c;
        else res += c;
    }
    return res;
}

map<fs::path, vector<pair<string, string>>> hashed;
bool compact = false;

// runs hash.py on every .cpp in a single python, each file ends with a line "\x01"
// hash.py prints each line followed by " [hash]" if it closes a block or by " " otherwise
void load_hashes(const vector<fs::path> &paths) {
    if (paths.empty() or not fs::exists(hash_script)) return;
    string cmd = "python3 -c 'import sys, runpy\nfor f in sys.argv[1:]:\n"
                 "    sys.argv = [\"\", f]; runpy.run_path(\"" + hash_script + "\"); print(\"\\x01\")\n' ";
    for (auto &p : paths) cmd += " \"" + p.string() + "\"";
    FILE *pipe = popen(cmd.c_str(), "r");
    string out;
    char buf[1 << 16];
    for (size_t k; (k = fread(buf, 1, sizeof buf, pipe)) > 0;) out.append(buf, k);
    pclose(pipe);
    istringstream in(out);
    int i = 0;
    for (string line; i < paths.size() and getline(in, line);) {
        if (line == "\x01") i++;
        else hashed[paths[i]].push_back({line.substr(0, line.rfind(' ')), line.substr(line.rfind(' ') + 1)});
    }
}

// {line, hash}
vector<pair<string, string>> read_lines(const fs::path &path) {
    if (hashed.count(path)) return hashed[path];
    vector<pair<string, string>> res;
    ifstream in(path);
    for (string line; getline(in, line);) res.push_back({line, ""});
    return res;
}

// removes the space after the start of a comment outside strings and chars, the mark itself is hidden by header.tex,
// so "// Time: O(n)" is shown as "Time: O(n)", and the runs of spaces inside the comment become blank spaces, without
// the indentation guides of the code
string drop_comment_space(string line, const string &mark) {
    char quote = 0;
    for (int i = 0; i < line.size(); ++i) {
        if (quote) {
            if (line[i] == '\\') ++i;
            else if (line[i] == quote) quote = 0;
        } else if (line[i] == '"' or line[i] == '\'') {
            quote = line[i];
        } else if (line.compare(i, mark.size(), mark) == 0) {
            int s = i + mark.size();
            if (s < line.size() and line[s] == ' ') line.erase(s, 1);
            string rest;
            for (int j = s; j < line.size();) {
                int k = j;
                while (k < line.size() and line[k] == ' ') k++;
                if (k - j >= 2 and (line.compare(k, 2, "O(") == 0 or line.compare(k, 2, "S(") == 0)) {
                    rest += "(*@\\codecost{" + line.substr(k) + "}@*)";
                    break;
                }
                if (k - j >= 2) rest += "(*@\\codespace{" + to_string(k - j) + "}@*)", j = k;
                else rest += line[j++];
            }
            line = line.substr(0, s) + rest;
            break;
        }
    }
    return line;
}

// marks the names of the structs of the file and the names right before a '(', outside comments, strings and chars,
// for header.tex to color them as types and functions
string mark_names(const string &line, const set<string> &types, bool &block) {
    static const set<string> keywords = {"if", "else", "for", "while", "do", "return", "switch", "case", "catch", "throw",
        "sizeof", "alignof", "decltype", "static_cast", "const_cast", "reinterpret_cast", "dynamic_cast", "and", "or", "not",
        "int", "long", "short", "char", "bool", "float", "double", "void", "auto", "unsigned", "signed", "new", "delete",
        "operator", "template", "typename", "array", "vector", "string", "map", "pair", "tuple", "queue", "deque", "stack",
        "priority_queue", "multiset", "multimap", "unordered_map", "unordered_set"};
    string res;
    for (int i = 0; i < line.size(); ++i) {
        if (block) {
            if (line.compare(i, 2, "*/") == 0) block = false, res += line[i++];
        } else if (line.compare(i, 2, "//") == 0) {
            return res + line.substr(i);
        } else if (line.compare(i, 2, "/*") == 0) {
            block = true, res += line[i++];
        } else if (line[i] == '"' or line[i] == '\'') {
            int j = i + 1;
            while (j < line.size() and line[j] != line[i]) j += line[j] == '\\' ? 2 : 1;
            res += line.substr(i, j - i), i = j;
        } else if (isalnum(line[i]) or line[i] == '_') {
            int j = i;
            while (j < line.size() and (isalnum(line[j]) or line[j] == '_')) j++;
            string word = line.substr(i, j - i);
            string name = regex_replace(word, regex("_"), "\\_");
            if (types.count(word)) res += "(*@\\ty{" + name + "}@*)";
            else if (isdigit(word[0]) or j == line.size() or line[j] != '(' or keywords.count(word)) res += word;
            else res += "(*@\\fn{" + name + "}@*)";
            i = j - 1;
            continue;
        }
        if (i < line.size()) res += line[i];
    }
    return res;
}

void print_code(const fs::path &path) {
    auto lines = read_lines(path);
    int unit = 0;
    bool tabs = false;
    for (auto &[line, h] : lines) {
        erase_if(line, [](unsigned char c) { return c < 32 and c != '\t'; });
        while (not line.empty() and isspace(line.back())) line.pop_back();
        tabs |= line.starts_with('\t');
        if (not line.empty()) unit = gcd(unit, (int) line.find_first_not_of(' '));
    }
    // indentation of 4 spaces becomes 2, blank lines in sequence become one
    vector<pair<string, string>> out;
    for (auto &[line, h] : lines) {
        if (line.empty() and (out.empty() or out.back().first.empty())) continue;
        if (not tabs and unit > 2 and unit % 2 == 0 and not line.empty()) {
            int k = line.find_first_not_of(' ');
            line.erase(0, k - k / (unit / 2));
        }
        out.push_back({line, h});
    }
    while (not out.empty() and out.back().first.empty()) out.pop_back();
    // a cost after 2 or more spaces at the end of a comment goes to the right of the line, or to a line of its own
    // when both do not fit in a column, of about 74 characters, or 82 with -compact
    if (path.extension() == ".cpp") {
        // the costs are the O(...) and S(...) at the end of a comment that is not a Note, after a single space
        regex tail("^(\\s*// (?!Note:).*?\\S) ((?:[OS]\\((?:[^()]|\\([^()]*\\))*\\) ?)+)$");
        for (auto &[line, h] : out) line = regex_replace(line, tail, "$1  $2");
        vector<pair<string, string>> split;
        regex cost("^(\\s*//.*\\S)  +([OS]\\(.*)$");
        smatch m;
        for (auto &[line, h] : out) {
            int indent = line.find_first_not_of(' '), width = line.size() - indent + indent / 2 - 2;
            if (regex_match(line, m, cost) and width > (compact ? 81 : 73)) {
                split.push_back({m[1], h});
                split.push_back({string(indent, ' ') + "//   " + string(m[2]), ""});
            } else {
                split.push_back({line, h});
            }
        }
        out = split;
    }
    // with -compact a line with only closing marks, like } or };, goes to the end of the line above, keeping the hash
    // of the bigger block, unless the line above is blank or ends in a comment
    if (compact and path.extension() == ".cpp") {
        vector<pair<string, string>> merged;
        for (auto &[line, h] : out) {
            int k = line.find_first_not_of(' ');
            bool closing = k != string::npos and line[k] == '}' and line.find_first_not_of("});] ", k) == string::npos;
            bool above = not merged.empty() and not merged.back().first.empty();
            if (closing and above and merged.back().first.find("//") == string::npos) {
                merged.back().first += " " + line.substr(k);
                if (not h.empty()) merged.back().second = h;
            } else {
                merged.push_back({line, h});
            }
        }
        out = merged;
    }

    // C++ is the default language of header.tex, setting it again would drop its extra keywords and colors
    string ext = path.extension(), options = ext == ".py" ? "language=Python" : ext == ".sh" ? "language=bash" : "";
    if (not options.empty()) options += ", style=hashcomment";
    if (ranges::any_of(out, [](auto &p) { return not p.second.empty(); })) options += (options.empty() ? "" : ", ") + string("style=hashed");
    // the names after struct or class are the types of the file, like dinic and edge
    set<string> types;
    regex declaration("\\b(struct|class)\\s+([A-Za-z_]\\w*)");
    for (auto &[line, h] : out) {
        for (sregex_iterator it(line.begin(), line.end(), declaration), end; it != end; ++it) types.insert((*it)[2]);
    }
    bool block = false;
    if (ext == ".cpp") for (auto &[line, h] : out) line = mark_names(line, types, block);
    for (auto &[line, h] : out) line = drop_comment_space(line, ext == ".cpp" ? "//" : "#");
    if (options.find("hashed") == string::npos and ranges::any_of(out, [](auto &p) { return p.first.find("(*@") != string::npos; })) options += (options.empty() ? "" : ", ") + string("style=hashed");
    // a blank line ends the listing and starts another after \codegap, a smaller space than a whole line
    string begin = "\\begin{lstlisting}" + (options.empty() ? "" : "[" + options + "]") + "\n";
    cout << begin;
    for (auto &[line, h] : out) {
        if (line.empty()) cout << "\\end{lstlisting}\\codegap\n" << begin;
        else cout << line << (h.empty() ? "" : "(*@\\codehash{" + h.substr(1, h.size() - 2) + "}@*)") << '\n';
    }
    cout << "\\end{lstlisting}\n";
}

// sections are the folders of the root, files are found recursively, the ones of the section first and then each
// subfolder, sorted by name inside each, with the .tex first
vector<pair<string, vector<file>>> load_sections() {
    vector<fs::path> folders;
    for (auto &e : fs::directory_iterator(root)) {
        string name = e.path().filename();
        if (e.is_directory() and name[0] != '.' and name != "latex" and name != "pdf") folders.push_back(e.path());
    }
    ranges::sort(folders);
    vector<pair<string, vector<file>>> sections;
    for (auto &folder : folders) {
        vector<pair<string, file>> files;
        for (auto &e : fs::recursive_directory_iterator(folder)) {
            fs::path p = e.path(), rel = fs::relative(p, folder);
            string ext = p.extension(), sub = rel.parent_path();
            if (not e.is_regular_file() or (ext != ".cpp" and ext != ".py" and ext != ".sh" and ext != ".tex")) continue;
            string key = (sub.empty() ? "0" : "1" + sub) + "/" + rel.stem().string() + (ext == ".tex" ? "." : ext);
            ranges::transform(key, key.begin(), ::tolower);
            files.push_back({key, {p.stem(), sub.empty() ? "" : sub + "/", p}});
        }
        if (files.empty()) continue;
        ranges::sort(files, {}, &pair<string, file>::first);
        sections.push_back({folder.filename(), {}});
        for (auto &[key, f] : files) sections.back().second.push_back(f);
    }
    return sections;
}

int main(int argc, char **argv) {
    ifstream header("header.tex");
    if (not header) return cerr << "header.tex not found, run from latex/\n", 1;
    auto sections = load_sections();
    // arguments: the title, -black, which leaves every section in black, -half, with pages of half a sheet,
    // -compact, with everything closer and the closing braces on the line above, -modern, with the text of the .tex in
    // a sans serif font, and -jetbrains, with the code in JetBrains Mono (given by generate.sh with -modern when the
    // font was found)
    string title = "Competitive Programming Library";
    for (int i = 1; i < argc; ++i) {
        if (string(argv[i]) == "-black") cout << "\\def\\blacksections{}\n";
        else if (string(argv[i]) == "-half") cout << "\\def\\halfpage{}\n";
        else if (string(argv[i]) == "-compact") cout << "\\def\\compactmode{}\n", compact = true;
        else if (string(argv[i]) == "-modern") cout << "\\def\\modernmode{}\n";
        else if (string(argv[i]) == "-jetbrains") cout << "\\def\\jetbrainsfont{}\n";
        else title = argv[i];
    }
    cout << "\\def\\notebooktitle{" << escape(title) << "}\n";
    cout << "\\def\\numsections{" << sections.size() << "}\n";
    cout << header.rdbuf();
    vector<fs::path> cpps;
    for (auto &[name, files] : sections) for (auto &f : files) if (f.path.extension() == ".cpp") cpps.push_back(f.path);
    load_hashes(cpps);

    // index, a name that repeats in the same folder (like x.tex and x.cpp) appears once, linking to the first, and each
    // subfolder starts with its name
    cout << "\\tocbegin\n";
    for (int s = 0, id = 0; s < sections.size(); ++s) {
        auto &[name, files] = sections[s];
        if (s) cout << "\\tocgap\n";
        cout << "\\tocbar{" << s + 1 << "}{" << escape(name) << "}\n";
        vector<int> items;
        for (int i = 0; i < files.size(); ++i) {
            if (i == 0 or files[i].name != files[i - 1].name or files[i].folder != files[i - 1].folder) items.push_back(i);
        }
        for (int i = 0; i < items.size(); ++i) {
            auto &f = files[items[i]];
            if (f.folder != (i == 0 ? "" : files[items[i - 1]].folder)) {
                cout << "\\tocsub{" << s + 1 << "}{" << escape(f.folder.substr(0, f.folder.size() - 1)) << "}\n";
            }
            cout << "\\tocitem{" << s + 1 << "}{" << id + items[i] + 1 << "}{" << escape(f.name) << "}\n";
            if (items.size() > 1 and (i == 0 or i == items.size() - 2)) cout << "\\nobreak\n";
        }
        id += files.size();
    }
    cout << "\\tocend\n\\par\\vspace{1pt}\\hrule height 0.4pt\\vspace{1pt}\n";

    int id = 0;
    for (int s = 0; s < sections.size(); ++s) {
        auto &[name, files] = sections[s];
        cout << "\\secbar{" << s + 1 << "}{" << escape(name) << "}\n";
        for (auto &f : files) {
            cout << "\\filebar{" << ++id << "}{" << escape(f.name) << "}{" << escape(f.folder) << "}\n";
            if (f.path.extension() == ".tex") cout << "\\texfile{" << f.path.string() << "}\n";
            else print_code(f.path);
        }
    }
    cout << "\\end{multicols*}\n\\end{document}\n";
    cerr << id << " files in " << sections.size() << " sections\n";
}
