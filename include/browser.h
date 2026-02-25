/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#ifndef BROWSER_H
#define BROWSER_H

#include "tab.h"

struct tab_node {
    struct tab *tab;
    struct tab_node *next;
    struct tab_node *prev;
};

struct tab_list {
    struct tab_node *sentinel;
};

struct browser {
    struct tab *current_tab;
    struct tab_list *tabs;
};

struct browser *create_browser(); // functie de creare a unui browser
void add_tab(struct browser *browser, struct tab *new_tab); // functie de adaugare a unui tab in browser
void print(struct browser *browser); // functie de afisare a id-urilor tab-urilor din browser
void close_tab(struct browser *browser, int id); // functie de inchidere a unui tab din browser
void open_tab(struct browser *browser, int id);
void open_next(struct browser *browser);
void open_prev(struct browser *browser);
void print_history(struct browser *browser, int id);
#endif