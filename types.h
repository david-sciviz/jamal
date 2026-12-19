#ifndef __JAMAL_TYPES_H
#define __JAMAL_TYPES_H

#include <string>
#include <vector>
#include <iostream>

enum TokenTypes { NA, WHITESPACE, OPEN_PAREN, CLOSE_PAREN,
                  COMMENT, QUOTE, BOOLEAN, IDENTIFIER, NUMBER, JUNK};

//
// JamalType base class for all Jamal Types
//
class JamalType {
    public:
        JamalType() { }
        JamalType(TokenTypes token, std::string str) :
            j_token(token),
            j_string(str) { }
        virtual ~JamalType() { }

        void print() { this->print_indent(0); }
        virtual void print_indent(int ind) { }

        std::string get_string() { return j_string; }
    protected:
        TokenTypes j_token;
        std::string j_string;
};
typedef JamalType* JamalTypePtr;

//
// List type ('()'s, '{}'s, '[]'s)
//
class JamalList : public JamalType {
    public:
        JamalList(TokenTypes token, std::string str,
                  std::string end, std::vector<JamalTypePtr> *ast) :
                  j_end(end), j_value(ast) {
            j_token  = token;
            j_string = str;
        }

        ~JamalList() {
            for (auto i : *j_value) delete i;
            delete j_value;
        }

        void print_indent(int ind) {
            std::cout <<j_string;
            for (auto i : *j_value) i->print_indent(ind+4);
            std::cout <<j_end <<' ';
        }
 
    private:
        std::vector<JamalTypePtr> *j_value;
        std::string j_end;
};

//
// Atom type - for now the catch-all
//
class JamalAtom : public JamalType {
    public:
        JamalAtom() { }
        JamalAtom(TokenTypes token, std::string str) {
            this->j_token = token;
            this->j_string = str;
        }
        ~JamalAtom() { }

        void print_indent(int ind) { std::cout <<this->j_string;
                                         if (this->j_token == COMMENT) std::cout <<std::endl;
                                         else std::cout <<' '; }
    public:
};


// Originally modeled after the Atom type from the MAL reference implementation
// I removed the 'JamalType' reference below, which probably should be stuck
// back in there if I want to distinguish between atoms and non-atoms at a
// later point.

//class JamalAtom : public JamalType {
//    public:
//        JamalAtom() { }
//        JamalAtom(TokenTypes token, std::string str) { this->j_token = token; this->j_string = str;  j_value = new JamalType(token, str); }
//        ~JamalAtom() { delete j_value; }
//
//    void print_indent(int ind) { j_value->print_indent(ind); std::cout <<"test: " <<this->j_string <<":tset "; } 
//    public:
//        JamalType *j_value;
//};


//
// Generic catch-all for numbers. Will make integers and other types later
//
class JamalNumber : public JamalType {
    public:
        JamalNumber() { }
        JamalNumber(TokenTypes token, std::string str) {
            this->j_token  = token;
            this->j_string = str;
            j_value = stod(str);
        }
        ~JamalNumber() { }

        void print_indent(int ind) { std::cout <<this->j_value <<' '; } 
    public:
        double j_value;
};


//
// Jamal Boolean type
//
class JamalBoolean : public JamalType {
    public:
        JamalBoolean() { }
        JamalBoolean(TokenTypes token, std::string str) {
            this->j_token  = token;
            this->j_string = str;
            if (str == "true") j_value = true;
            else j_value=false;
        }
        ~JamalBoolean() { }

        void print_indent(int ind) { std::cout <<this->j_value <<' '; } 
    public:
        bool j_value;
};

#endif
