#ifndef CK_TYPE_TRAITS_H
#define CK_TYPE_TRAITS_H

namespace ck
{

// from_member 从成员获取类
template <typename T>
struct from_member
{
    static_assert("You need to specify a member function!");
};

template <typename M, typename T>
struct from_member< M T::* >
{
    using type = T;
};

// normal_func 获得任意函数的普通函数形式
template <typename T>
struct normal_func
{
    using type = void;
};

template <typename R, typename ...Args>
struct normal_func< R(Args...) >
{
    using type = R(*)(Args...);
};

template <typename R, typename C, typename ...Args>
struct normal_func< R(C::*)(Args...) >
{
    using type = R(*)(Args...);
};


}

#endif // CK_TYPE_TRAITS_H
