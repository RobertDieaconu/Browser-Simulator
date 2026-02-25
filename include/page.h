/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#ifndef PAGE_H
#define PAGE_H

struct page
{
    int id;
    char url[50];
    char *description;
};

struct page *create_page(int id, const char url[], const char *description); // functie de creare a unei pagini generice

#endif
