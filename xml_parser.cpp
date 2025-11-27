#include "xml_parser.h"
#include <cctype>
#include <stdexcept>

XMLParser::XMLParser(const std::string& xmlContent) : xml(xmlContent), pos(0) {}

void XMLParser::skipWhitespace() {
    while (pos < xml.size() && std::isspace(xml[pos])) {
        pos++;
    }
}

char XMLParser::peek() {
    if (pos >= xml.size()) return '\0';
    return xml[pos];
}

char XMLParser::consume() {
    if (pos >= xml.size()) return '\0';
    return xml[pos++];
}

bool XMLParser::match(const std::string& str) {
    if (pos + str.size() > xml.size()) return false;
    return xml.substr(pos, str.size()) == str;
}

std::string XMLParser::parseTagName() {
    std::string name;
    while (pos < xml.size() && !std::isspace(xml[pos]) && xml[pos] != '>' && xml[pos] != '/') {
        name += consume();
    }
    return name;
}

std::map<std::string, std::string> XMLParser::parseAttributes() {
    std::map<std::string, std::string> attrs;

    while (true) {
        skipWhitespace();
        if (peek() == '>' || peek() == '/') break;

        std::string attrName;
        while (pos < xml.size() && xml[pos] != '=' && !std::isspace(xml[pos])) {
            attrName += consume();
        }

        if (attrName.empty()) break;

        skipWhitespace();
        if (consume() != '=') throw std::runtime_error("Expected '=' after attribute name");
        skipWhitespace();

        char quote = consume();
        if (quote != '"' && quote != '\'') throw std::runtime_error("Expected quote for attribute value");

        std::string attrValue;
        while (pos < xml.size() && xml[pos] != quote) {
            attrValue += consume();
        }
        consume();

        attrs[attrName] = attrValue;
    }

    return attrs;
}

std::string XMLParser::parseContent() {
    std::string content;
    while (pos < xml.size() && xml[pos] != '<') {
        content += consume();
    }

    size_t start = 0;
    while (start < content.size() && std::isspace(content[start])) start++;
    size_t end = content.size();
    while (end > start && std::isspace(content[end - 1])) end--;

    return content.substr(start, end - start);
}

XMLNode XMLParser::parseElement() {
    skipWhitespace();

    if (consume() != '<') throw std::runtime_error("Expected '<'");

    std::string tagName = parseTagName();
    XMLNode node(tagName);

    node.attributes = parseAttributes();

    skipWhitespace();

    if (match("/>")) {
        pos += 2;
        return node;
    }

    if (consume() != '>') throw std::runtime_error("Expected '>'");

    while (true) {
        skipWhitespace();

        if (match("</")) {
            pos += 2;
            std::string closeTag = parseTagName();
            if (closeTag != tagName) {
                throw std::runtime_error("Mismatched closing tag: expected " + tagName + ", got " + closeTag);
            }
            skipWhitespace();
            if (consume() != '>') throw std::runtime_error("Expected '>' after closing tag");
            break;
        }

        if (peek() == '<') {
            node.children.push_back(parseElement());
        } else {
            node.content += parseContent();
        }
    }

    return node;
}

XMLNode XMLParser::parse() {
    skipWhitespace();

    if (match("<?xml")) {
        while (pos < xml.size() && !match("?>")) {
            consume();
        }
        if (match("?>")) pos += 2;
    }

    return parseElement();
}
