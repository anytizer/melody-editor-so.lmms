// For scripted tests
//#define MELODYEDITOR_EXPORT __declspec(dllimport)



//  Works
//// to generate with LMMS
//#define MELODYEDITOR_EXPORT __declspec(dllexport)




// conditional
#ifndef MELODYEDITOR_LIBRARY
    #define MELODYEDITOR_EXPORT __declspec(dllexport)
#else
    #define MELODYEDITOR_EXPORT __declspec(dllimport)
#endif