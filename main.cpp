#include "main.h"

//
// Read
//
JamalTypePtr read() {
    std::string line(readline("jamal> "));
    std::cout <<"=Read=" <<std::endl;
    
    std::cout <<"calling read_form()" <<std::endl;
    Tokenizer tok(line);
    JamalTypePtr jal = read_form(tok);
    return jal;
}

JamalTypePtr read(std::string line) {
    std::cout <<"=Read (w/line)=" <<std::endl;
    
    std::cout <<"calling read_form()" <<std::endl;
    Tokenizer tok(line);
    JamalType *jal = read_form(tok);
    return jal;
}

//
// Eval
//
JamalTypePtr eval(JamalType* jal) {
    std::cout <<"=Eval=" <<std::endl;
    return jal;
}

//
// Print
//
JamalTypePtr print(JamalType *jal) {
    std::cout <<"=Print=" <<std::endl;
    print_string(jal);
    return jal;
}

//
// One rep of the REPL
//
int rep() {
    JamalTypePtr jal;
    jal = print(eval(read()));
    std::cout <<std::endl <<"=Done=" <<std::endl;
    delete jal;

    return 1;
}


int rep(std::string line) {
    JamalTypePtr jal;
    jal = print(eval(read(line)));
    std::cout <<std::endl <<"=Done=" <<std::endl;
    delete jal;

    return 1;
}

//
// The REPL (future REPL)
//
int repl() {
    int i=0;

    // Testing code
    //std::string line(" {(lambda (x) (+ 2.0 x)) 10} ; Comment til the end of line");
    //std::cout <<std::endl <<line <<std::endl <<std::endl;
    //rep(line);


    std::string line = "(lambda (x) (- 2 ; Comment\n x))";
    std::cout <<std::endl <<line <<std::endl <<std::endl;
    rep(line);

    // An actual REPL
    while (i == 0) {
        i = rep();
    }

    return 0;
}

int main() {
    JamalEnv *jamal_env = new JamalEnv();
    jamal_env->set("alpha", new JamalAtom(IDENTIFIER, "goofy"));
    jamal_env->set("pi", new JamalNumber(NUMBER, "3.14159265358979"));
    jamal_env->print();
    auto i = repl();
    delete jamal_env;
    return i;
}
