#pragma once
// Ignorowanie ostrze¿eñ o bibliotece STL
#pragma warning(disable: 4251)

#ifdef _BUILD
#define EXPORT_API __declspec(dllexport)
#else
#define EXPORT_API __declspec(dllimport)
#endif