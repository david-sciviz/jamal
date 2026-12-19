#include "environment.h"

JamalEnv::JamalEnv(JamalEnv *outer) : outer_env(outer) { }

JamalEnv::~JamalEnv() {
    for (const auto& key : std::views::keys(this->env) )
        delete this->env[key];
    delete outer_env;
    std::cout << "JamalEnv Destructor called" <<std::endl;
}

JamalEnv *JamalEnv::find(const std::string &symbol) {
    for (JamalEnv *cur_env = this; cur_env; cur_env = cur_env->outer_env) {
        if (cur_env->env.find(symbol) != cur_env->env.end()) {
            return cur_env;
        }
    } 
    return NULL;
}

JamalTypePtr JamalEnv::get(const std::string &symbol) {
    for (JamalEnv *cur_env = this; cur_env; cur_env = cur_env->outer_env) {
        auto itr = cur_env->env.find(symbol);
        if (itr != cur_env->env.end()) {
            return itr->second;
        }
    }
    // TODO: Handle what happens when we don't get something "$symbol not found"
    return NULL;
}

JamalTypePtr JamalEnv::set(const std::string &symbol, JamalTypePtr value) {
    env[symbol] = value;
    return value;
}

void JamalEnv::print() {
    for (const auto& key : std::views::keys(this->env)) {
        std::cout << key <<" => " <<this->env[key]->get_string() <<std::endl;
    }
}
