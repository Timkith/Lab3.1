#pragma once


struct Cardinal {
    bool inf {false};
    size_t len{0};
    static Cardinal finite(size_t len) { return Cardinal{false, len}; }
    static Cardinal infinite() { return Cardinal{true, 0}; }
};


