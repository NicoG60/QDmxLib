#ifndef UTILS_H
#define UTILS_H

#include <utility>
#include <type_traits>

template<class Func>
class Finally
{
public:
    Finally() = delete;
    Finally(const Finally&) = delete;
    Finally(Finally&&) = delete;

    template<class F>
    explicit Finally(F&& f) : _func(std::forward<F>(f)) {};

    ~Finally() { if(_shouldExec) _func(); }

    void disable() { _shouldExec = false; }
    void enable()  { _shouldExec = true;  }

private:
    bool _shouldExec = true;
    Func _func;
};


template<class F>
Finally(F&&) -> Finally<std::decay_t<F>>;

#endif // UTILS_H
