/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "page.h"
 
struct page *create_page(int id, const char url[], const char *description) {//functie de creare a unei pagini generice
       
        struct page *new_page = (struct page *)malloc(sizeof(struct page));
        new_page->id = id;
        strcpy(new_page->url, url);
        new_page->description = malloc(sizeof(char) * (strlen(description) + 1));
        strcpy(new_page->description, description);

        return new_page;
}
