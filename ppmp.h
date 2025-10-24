#ifndef PPMP_H
#define PPMP_H

#ifndef __GNUC__
#    error gnuc is required for ppmp.h
#endif

#define PPMP_PRAGMA(...) _Pragma(#__VA_ARGS__)
#define PPMP_REVIVE(m) PPMP_PRAGMA(push_macro(#m)) PPMP_PRAGMA(pop_macro(#m))
#define PPMP_ERROR(m) PPMP_PRAGMA(GCC error m)
#define PPMP__CAT(a,b) a##b
#define PPMP_CAT(a,b) PPMP__CAT(a,b)
#define PPMP_CHECK(...) PPMP_GET1(__VA_ARGS__,)
#define PPMP_EAT(...)

#define PPMP_GET0(_0,...) _0
#define PPMP_GET1(_0,_1,...) _1

#define PPMP_NOT(a) PPMP_CAT(PPMP_GET,a) (1,0)
#define PPMP_AND(a,b) PPMP_CAT(PPMP_GET,a) (0,b)
#define PPMP_OR(a,b) PPMP_CAT(PPMP_GET,a) (b,1)

#define PPMP_NILP(n) PPMP_GET1(__VA_OPT__(,) 1,0)
#define PPMP__LISTP(...) ,1
#define PPMP_LISTP(n) PPMP_CHECK(PPMP__LISTP n, 0)

#define PPMP_IF(cond,t,f) PPMP_CAT(PPMP_IF_,cond) (t,f)
#define PPMP_IF_0(t,f) f
#define PPMP_IF_1(t,f) t

#define PPMP_CALL_WHEN(cond,fn) PPMP_IF(cond,fn,PPMP_EAT)

#define PPMP_CAR(n,...) n
#define PPMP_CDR(n,...) __VA_OPT__((__VA_ARGS__))
#define PPMP_REST(n,...) __VA_ARGS__

#define PPMP_FOREACH(fn,list) PPMP_REVIVE(PPMP_FOREACH)     \
        PPMP_CALL_WHEN(PPMP_LISTP(list),                    \
                       fn) (PPMP_CAR list)                  \
        PPMP_CALL_WHEN(PPMP_LISTP(list),                    \
                       PPMP_FOREACH) (fn, PPMP_CDR list)

#endif // PPMP_H
