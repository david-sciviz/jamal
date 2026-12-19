#ifndef __JAMAL_ENVIRONMENT_H
#define __JAMAL_ENVIRONMENT_H

#include <map>
#include <string>
#include <ranges>

#include "types.h"

class JamalEnv {
    public:
        JamalEnv(JamalEnv *outer = NULL);
    //JamalEnv(JamalEnv *outer,
    //        const StringVec &bindings,
//            ??);
        ~JamalEnv();

        JamalEnv*    find(const std::string &symbol);
        JamalTypePtr get(const std::string &symbol);
        JamalTypePtr set(const std::string &symbol, JamalTypePtr value);

        void print();

    private:
        std::map<std::string, JamalTypePtr> env;
        JamalEnv *outer_env;
};

#endif
