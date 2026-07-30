/*
====================
LINKS & SOURCES
====================
1. https://oberon00.github.io/cpptutorial/proc/hello-world.html     -> executable maken
2. https://en.cppreference.com/w/cpp/regex.html                     -> regex library
3. https://www.doxygen.nl/manual/xmlcmds.html                       -> structuur XML doxygen
4.

P.S. Dit is een beke overkill, maar meneer zei dat we de contracts moesten automatiseren zodat het
up to date blijft, was ook wel gw interessant en tof tbh
 */

/**
 * generate_contracts.cpp
 * ======================
 * Leest de Doxygen XML-uitvoer (docs/xml/) en genereert contracts.md.
 * Vereist dat Doxygen al gedraaid is (GENERATE_XML = YES staat al in de Doxyfile).
 *
 * Compileren:
 * voor MacOS (in terminal)
 *     g++ -std=c++20 -O2 -o generate_contracts generate_contracts.cpp
 * voor Windows ( in w64devkit)
 *     g++ -std=c++20 -O2 -o generate_contracts.exe generate_contracts.cpp
 *
 * Gebruik:
 *     ./generate_contracts
 */

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace std;

// ================================================================
// Minimale XML-parser
// ================================================================

struct XNode {
    string tag;
    map<string, string> attr;
    string text;          // directe tekstinhoud (samengevoegd uit tekstknopen)
    vector<XNode> kids;
};

static string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

static string unesc(const string& s) {
    string out; out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ) {
        if (s[i] != '&') { out += s[i++]; continue; }
        size_t j = s.find(';', i);
        if (j == string::npos) { out += s[i++]; continue; }
        string e = s.substr(i + 1, j - i - 1);
        if      (e == "amp")  out += '&';
        else if (e == "lt")   out += '<';
        else if (e == "gt")   out += '>';
        else if (e == "quot") out += '"';
        else if (e == "apos") out += '\'';
        else out += s.substr(i, j - i + 1);
        i = j + 1;
    }
    return out;
}

static void parseChildren(const string& s, size_t& i, vector<XNode>& out);

static XNode parseElem(const string& s, size_t& i) {
    XNode n;
    // tagnaam
    size_t t0 = i;
    while (i < s.size() && s[i] != ' ' && s[i] != '\t' && s[i] != '\n' && s[i] != '\r' && s[i] != '>' && s[i] != '/') i++;
    n.tag = s.substr(t0, i - t0);
    // attributen
    while (i < s.size() && s[i] != '>' && s[i] != '/') {
        while (i < s.size() && (s[i]==' '||s[i]=='\t'||s[i]=='\n'||s[i]=='\r')) i++;
        if (i >= s.size() || s[i] == '>' || s[i] == '/') break;
        size_t a0 = i;
        while (i < s.size() && s[i] != '=' && s[i] != '>' && s[i] != ' ' && s[i] != '\t' && s[i] != '\n') i++;
        string aname = s.substr(a0, i - a0);
        if (i >= s.size() || s[i] != '=') { n.attr[aname] = ""; continue; }
        i++;
        char q = (i < s.size()) ? s[i++] : '"';
        if (q != '"' && q != '\'') { i--; continue; }
        size_t v0 = i;
        while (i < s.size() && s[i] != q) i++;
        n.attr[aname] = s.substr(v0, i - v0);
        if (i < s.size()) i++;
    }
    if (i < s.size() && s[i] == '/') { // zelfsluitend
        while (i < s.size() && s[i] != '>') i++;
        if (i < s.size()) i++;
        return n;
    }
    if (i < s.size() && s[i] == '>') i++;
    parseChildren(s, i, n.kids);
    // sluitende tag overslaan
    while (i < s.size() && s[i] != '>') i++;
    if (i < s.size()) i++;
    // tekst samenvoegen uit tekstknopen
    for (auto& k : n.kids) if (k.tag.empty()) n.text += k.text;
    return n;
}

static void parseChildren(const string& s, size_t& i, vector<XNode>& out) {
    while (i < s.size()) {
        if (s[i] != '<') {
            size_t t0 = i;
            while (i < s.size() && s[i] != '<') i++;
            auto txt = unesc(s.substr(t0, i - t0));
            if (!trim(txt).empty()) { XNode t; t.text = txt; out.push_back(t); }
            continue;
        }
        i++;
        if (i >= s.size()) break;
        if (s[i] == '/') break; // sluitende tag → stop
        if (s[i] == '!') {      // commentaar
            if (i+2 < s.size() && s[i+1]=='-' && s[i+2]=='-') {
                i += 3;
                while (i+2 < s.size() && !(s[i]=='-'&&s[i+1]=='-'&&s[i+2]=='>')) i++;
                i = min(i+3, s.size());
            } else {
                while (i < s.size() && s[i] != '>') i++;
                if (i < s.size()) i++;
            }
            continue;
        }
        if (s[i] == '?') { // verwerkingsinstructie
            while (i < s.size() && s[i] != '>') i++;
            if (i < s.size()) i++;
            continue;
        }
        out.push_back(parseElem(s, i));
    }
}

static XNode parseXml(const string& src) {
    size_t i = 0;
    XNode root; root.tag = "__root__";
    parseChildren(src, i, root.kids);
    return root;
}

// ================================================================
// XML-hulpfuncties
// ================================================================

static const XNode* child(const XNode& n, const string& tag) {
    for (auto& k : n.kids) if (k.tag == tag) return &k;
    return nullptr;
}

static vector<const XNode*> children(const XNode& n, const string& tag) {
    vector<const XNode*> r;
    for (auto& k : n.kids) if (k.tag == tag) r.push_back(&k);
    return r;
}

static void findAll(const XNode& n, const string& tag, vector<const XNode*>& out) {
    for (auto& k : n.kids) {
        if (k.tag == tag) out.push_back(&k);
        findAll(k, tag, out);
    }
}

// Tekst van een node recursief samenvoegen
static string innerText(const XNode& n) {
    if (n.tag.empty()) return trim(n.text);
    string r;
    for (auto& k : n.kids) {
        auto t = innerText(k);
        if (!t.empty()) { if (!r.empty()) r += " "; r += t; }
    }
    return trim(r);
}

// ================================================================
// Doxygen-specifieke extractie
// ================================================================

struct FuncEntry {
    string signature;
    string brief;
    vector<pair<string,string>> params; // naam, beschrijving
    string returns;
    vector<string> pre;
    vector<string> post;
    vector<string> see;
};

static string buildSignature(const XNode& mdef) {
    string sig;
    if (auto* t = child(mdef, "type")) { auto s = innerText(*t); if (!s.empty()) sig = s + " "; }
    if (auto* nm = child(mdef, "name")) sig += innerText(*nm);
    if (auto* args = child(mdef, "argsstring")) sig += innerText(*args);
    return sig;
}

static void parseDetailedDesc(const XNode& n, FuncEntry& fe) {
    // simplesects: return, pre, post, see
    vector<const XNode*> simpsects;
    findAll(n, "simplesect", simpsects);
    for (auto* ss : simpsects) {
        auto it = ss->attr.find("kind");
        if (it == ss->attr.end()) continue;
        string txt;
        if (auto* p = child(*ss, "para")) txt = innerText(*p);
        else txt = innerText(*ss);
        if      (it->second == "return") fe.returns = txt;
        else if (it->second == "pre")    fe.pre.push_back(txt);
        else if (it->second == "post")   fe.post.push_back(txt);
        else if (it->second == "see")    fe.see.push_back(txt);
    }
    // parameters
    vector<const XNode*> paramlists;
    findAll(n, "parameterlist", paramlists);
    for (auto* pl : paramlists) {
        auto it = pl->attr.find("kind");
        if (it == pl->attr.end() || it->second != "param") continue;
        for (auto* item : children(*pl, "parameteritem")) {
            string pname, pdesc;
            if (auto* pnl = child(*item, "parameternamelist"))
                if (auto* pn = child(*pnl, "parametername")) pname = innerText(*pn);
            if (auto* pd = child(*item, "parameterdescription")) pdesc = innerText(*pd);
            if (!pname.empty()) fe.params.push_back({pname, pdesc});
        }
    }
}

static vector<FuncEntry> extractFunctions(const XNode& docRoot) {
    vector<FuncEntry> result;
    vector<const XNode*> comps;
    findAll(docRoot, "compounddef", comps);
    if (comps.empty()) return result;

    for (auto* sec : children(*comps[0], "sectiondef")) {
        auto kit = sec->attr.find("kind");
        if (kit == sec->attr.end()) continue;
        if (kit->second.find("public") == string::npos) continue;

        for (auto* mdef : children(*sec, "memberdef")) {
            auto mit = mdef->attr.find("kind");
            if (mit == mdef->attr.end() || mit->second != "function") continue;

            FuncEntry fe;
            fe.signature = buildSignature(*mdef);
            if (auto* bd = child(*mdef, "briefdescription")) fe.brief = innerText(*bd);
            if (auto* dd = child(*mdef, "detaileddescription")) parseDetailedDesc(*dd, fe);
            result.push_back(fe);
        }
    }
    return result;
}

// ================================================================
// CPP-parser: REQUIRE / ENSURE macros
// ================================================================

struct MacroEntry {
    string kind;
    string condition;
    string message;
    string ownerFunc;
};

static string collapseWs(const string& s) {
    string out; bool sp = false;
    for (char c : s) {
        if (isspace((unsigned char)c)) { if (!sp) { out += ' '; sp = true; } }
        else { out += c; sp = false; }
    }
    return trim(out);
}

static string extractFuncName(const string& decl) {
    regex re(R"((~?\w+)\s*\()");
    smatch m; string last;
    for (auto it = sregex_iterator(decl.begin(), decl.end(), re); it != sregex_iterator(); ++it)
        last = (*it)[1].str();
    return last;
}

static vector<MacroEntry> parseCpp(const string& content) {
    vector<pair<size_t,string>> funcs;
    regex funcRe(R"((?:[\w:<>*&,\s]+)\s+(\w+::[\w~]+)\s*\([^)]*\)\s*(?:const\s*)?\{)",
                 regex::ECMAScript | regex::multiline);
    for (auto it = sregex_iterator(content.begin(), content.end(), funcRe); it != sregex_iterator(); ++it)
        funcs.push_back({(size_t)it->position(), (*it)[1].str()});
    funcs.push_back({content.size(), "__END__"});

    regex macroRe(R"DELIM(\b(REQUIRE|ENSURE)\(\s*([\s\S]*?),\s*"([\s\S]*?)"\s*\)\s*;)DELIM");
    vector<MacroEntry> entries;
    for (auto it = sregex_iterator(content.begin(), content.end(), macroRe); it != sregex_iterator(); ++it) {
        size_t pos = (size_t)it->position();
        MacroEntry me;
        me.kind      = (*it)[1].str();
        me.condition = collapseWs((*it)[2].str());
        me.message   = trim((*it)[3].str());
        me.ownerFunc = "global";
        for (size_t i = 0; i + 1 < funcs.size(); ++i)
            if (funcs[i].first <= pos && pos < funcs[i+1].first)
                { me.ownerFunc = funcs[i].second; break; }
        entries.push_back(me);
    }
    return entries;
}

// ================================================================
// Bestandshulpfuncties
// ================================================================
static string readFile(const fs::path& p) {
    ifstream f(p); if (!f) return {};
    ostringstream ss; ss << f.rdbuf();
    return ss.str();
}

static const vector<string> SKIP_DIRS = {"gtest", "XMLparser", "tests", "docs", "build", "cmake-build-debug"};

static vector<fs::path> collectFiles(const fs::path& root, const string& ext) {
    vector<fs::path> result;
    for (auto& e : fs::recursive_directory_iterator(root)) {
        if (!e.is_regular_file() || e.path().extension() != ext) continue;
        bool skip = false;
        for (const auto& part : fs::relative(e.path(), root))
            if (find(SKIP_DIRS.begin(), SKIP_DIRS.end(), part.string()) != SKIP_DIRS.end())
                { skip = true; break; }
        if (!skip) result.push_back(e.path());
    }
    sort(result.begin(), result.end());
    return result;
}

// ================================================================
// Markdown-generatie
// ================================================================

static string formatEntry(const FuncEntry& fe, const vector<MacroEntry>& allMacros, const string& className) {
    ostringstream out;
    if (!fe.brief.empty()) out << fe.brief << "\n\n";

    if (!fe.params.empty()) {
        out << "**parameters:**\n";
        for (auto& [n, d] : fe.params) out << "- " << n << ": " << d << "\n";
        out << "\n";
    }
    if (!fe.returns.empty()) out << "**returns:** " << fe.returns << "\n\n";

    // pre: @pre uit Doxygen + REQUIRE macros uit .cpp
    auto preItems = fe.pre;
    auto funcName = extractFuncName(fe.signature);
    string qualifiedName = className + "::" + funcName;
    // Note: matches by Class::method only, not full signature — fine while no class has overloaded checked methods.
    for (auto& m : allMacros)
        if (m.kind == "REQUIRE" && !funcName.empty() && m.ownerFunc == qualifiedName)
            preItems.push_back("REQUIRE(" + m.condition + ") - " + m.message);
    if (!preItems.empty()) {
        out << "**precondities:**\n";
        for (auto& item : preItems) out << "- " << item << "\n";
        out << "\n";
    }

    // post: @post uit Doxygen + ENSURE macros uit .cpp
    auto postItems = fe.post;
    for (auto& m : allMacros)
        if (m.kind == "ENSURE" && !funcName.empty() && m.ownerFunc == qualifiedName)
            postItems.push_back("ENSURE(" + m.condition + ") - " + m.message);
    if (!postItems.empty()) {
        out << "**postcondities:**\n";
        for (auto& item : postItems) out << "- " << item << "\n";
        out << "\n";
    }

    if (!fe.see.empty()) {
        string j; for (size_t i = 0; i < fe.see.size(); i++) { if (i) j += ", "; j += fe.see[i]; }
        out << "**zie ook:** " << j << "\n\n";
    }
    return out.str();
}

// ================================================================
// Main
// ================================================================

int main(int argc, char* argv[]) {
    fs::path root = ".";
    string outputFile = "contracts.md";
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--output" && i + 1 < argc) outputFile = argv[++i];
        else root = arg;
    }
    if (!fs::is_directory(root)) {
        cerr << "Fout: '" << root << "' is geen geldige map.\n";
        return 1;
    }

    fs::path xmlDir = root / "docs" / "xml";
    if (!fs::is_directory(xmlDir)) {
        cerr << "Fout: map '" << xmlDir.string() << "' niet gevonden.\n";
        cerr << "Draai eerst: doxygen Doxyfile\n";
        return 1;
    }

    // Lees index.xml om te weten welke compounds er zijn
    XNode indexXml = parseXml(readFile(xmlDir / "index.xml"));

    // Verzamel alle REQUIRE/ENSURE macros uit de .cpp-bestanden
    vector<MacroEntry> allMacros;
    for (auto& src : collectFiles(root, ".cpp"))
        for (auto& m : parseCpp(readFile(src)))
            allMacros.push_back(m);

    // Datum
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    char date[20];
    snprintf(date, sizeof(date), "%02d/%02d/%04d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);

    // Bouw Markdown op
    ostringstream md;
    md << "# Contracts Lists\n\n";
    md << "Laatste versie: " << date << "\n\n---\n\n";

    // Haal alle class/struct compounds op uit index.xml
    vector<pair<string,string>> toProcess; // (naam, refid)
    vector<const XNode*> compounds;
    findAll(indexXml, "compound", compounds);
    for (auto* c : compounds) {
        auto kit = c->attr.find("kind");
        if (kit == c->attr.end()) continue;
        if (kit->second != "class" && kit->second != "struct") continue;
        auto* nm = child(*c, "name");
        if (!nm) continue;
        string refid = c->attr.count("refid") ? c->attr.at("refid") : "";
        if (!refid.empty()) toProcess.push_back({innerText(*nm), refid});
    }
    sort(toProcess.begin(), toProcess.end());

    for (auto& [name, refid] : toProcess) {
        fs::path xmlFile = xmlDir / (refid + ".xml");
        if (!fs::exists(xmlFile)) continue;

        auto funcs = extractFunctions(parseXml(readFile(xmlFile)));
        if (funcs.empty()) continue;

        // Haal headerbestandsnaam op uit <includes> als die er is
        XNode doc = parseXml(readFile(xmlFile));
        string header = name + ".h";
        vector<const XNode*> includes;
        findAll(doc, "includes", includes);
        if (!includes.empty()) header = innerText(*includes[0]);

        md << "## " << header << "\n\n";
        for (auto& fe : funcs) {
            md << "### " << fe.signature << "\n\n";
            md << formatEntry(fe, allMacros, name);
            md << "---\n\n";
        }
    }

    ofstream out(root / outputFile);
    if (!out) { cerr << "Fout: kan '" << outputFile << "' niet aanmaken.\n"; return 1; }
    out << md.str();
    cout << "contracts geschreven naar: " << fs::absolute(root / outputFile).string() << "\n";
    return 0;
}
