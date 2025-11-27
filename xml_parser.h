#ifndef XML_PARSER_H
#define XML_PARSER_H

#include <string>
#include <vector>
#include <map>

class XMLNode {
public:
    std::string name;
    std::string content;
    std::map<std::string, std::string> attributes;
    std::vector<XMLNode> children;

    XMLNode() = default;
    XMLNode(const std::string& n) : name(n) {}
};

class XMLParser {
private:
    std::string xml;
    size_t pos;

    void skipWhitespace();
    char peek();
    char consume();
    bool match(const std::string& str);
    std::string parseTagName();
    std::map<std::string, std::string> parseAttributes();
    std::string parseContent();
    XMLNode parseElement();

public:
    XMLParser(const std::string& xmlContent);
    XMLNode parse();
};

#endif
