#include "xml_parser.h"
#include <iostream>

void printNode(const XMLNode& node, int indent = 0) {
    std::string indentStr(indent * 2, ' ');

    std::cout << indentStr << "<" << node.name;

    for (const auto& attr : node.attributes) {
        std::cout << " " << attr.first << "=\"" << attr.second << "\"";
    }

    if (node.children.empty() && node.content.empty()) {
        std::cout << " />" << std::endl;
        return;
    }

    std::cout << ">";

    if (!node.content.empty() && node.children.empty()) {
        std::cout << node.content << "</" << node.name << ">" << std::endl;
        return;
    }

    std::cout << std::endl;

    if (!node.content.empty()) {
        std::cout << indentStr << "  " << node.content << std::endl;
    }

    for (const auto& child : node.children) {
        printNode(child, indent + 1);
    }

    std::cout << indentStr << "</" << node.name << ">" << std::endl;
}

int main() {
    std::string xmlData = R"(
        <?xml version="1.0" encoding="UTF-8"?>
        <catalog>
            <book id="1" category="fiction">
                <title>The Great Gatsby</title>
                <author>F. Scott Fitzgerald</author>
                <year>1925</year>
            </book>
            <book id="2" category="science">
                <title>A Brief History of Time</title>
                <author>Stephen Hawking</author>
                <year>1988</year>
            </book>
            <empty />
        </catalog>
    )";

    try {
        XMLParser parser(xmlData);
        XMLNode root = parser.parse();

        std::cout << "Parsed XML:" << std::endl;
        printNode(root);

        std::cout << "\n--- Accessing data ---" << std::endl;
        std::cout << "Root: " << root.name << std::endl;
        std::cout << "Children count: " << root.children.size() << std::endl;

        if (!root.children.empty()) {
            const XMLNode& firstBook = root.children[0];
            std::cout << "\nFirst book ID: " << firstBook.attributes.at("id") << std::endl;
            std::cout << "First book category: " << firstBook.attributes.at("category") << std::endl;

            for (const auto& field : firstBook.children) {
                std::cout << "  " << field.name << ": " << field.content << std::endl;
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
