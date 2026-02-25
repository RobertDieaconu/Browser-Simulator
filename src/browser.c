/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "page.h"
#include "tab.h"
#include "browser.h"

struct browser *create_browser() {
    struct browser *new_browser = (struct browser *)malloc(sizeof(struct browser));
    new_browser->tabs = (struct tab_list *)malloc(sizeof(struct tab_list));

    new_browser->tabs->sentinel = (struct tab_node *)malloc(sizeof(struct tab_node)); 
    new_browser->tabs->sentinel->tab = create_tab(-1); 
    new_browser->tabs->sentinel->next = (struct tab_node *)malloc(sizeof(struct tab_node));
    new_browser->tabs->sentinel->next->tab = create_tab(0);
    new_browser->tabs->sentinel->prev = new_browser->tabs->sentinel->next;
    new_browser->tabs->sentinel->next->prev = new_browser->tabs->sentinel;
    new_browser->tabs->sentinel->next->next = new_browser->tabs->sentinel; 

    new_browser->current_tab = new_browser->tabs->sentinel->next->tab;

    return new_browser;
}

void add_tab(struct browser *browser, struct tab *new_tab) {
    struct tab_node *new_node = (struct tab_node *)malloc(sizeof(struct tab_node));
    new_node->tab = new_tab;

    struct tab_node *last = browser->tabs->sentinel->prev;
    new_node->next = browser->tabs->sentinel;
    new_node->prev = last;
    last->next = new_node;
    browser->tabs->sentinel->prev = new_node;
    browser->current_tab = new_tab; 
}

void print(struct browser *browser) {
    struct tab_node *current = browser->tabs->sentinel->next;
    while(current->tab->id != browser->current_tab->id) { //aici ma duc pana ajung la tabul curent pentru ca afisarea trebuie facuta de la id ul curent
        current = current->next;
    }
    struct tab_node *start = current;
    fprintf(stdout, "%d ", current->tab->id);
    current = current->next;
    while (current != start) { 
        if (current->tab->id != -1) {//verific daca tab ul curent este santinela
        fprintf(stdout, "%d ", current->tab->id);
        }
        current = current->next;
    }
    fprintf(stdout, "\n%s\n", browser->current_tab->current_page->description);

}

void close_tab(struct browser *browser, int id) {

    if (id == 0) {
        fprintf(stdout, "403 Forbidden\n");
        return;
    }
    struct tab_node *current = browser->tabs->sentinel->next;
    while (current->tab->id != id) {
        current = current->next;
    }

    struct tab_node *prev_node = current->prev;
    struct tab_node *next_node = current->next;

    prev_node->next = next_node;
    next_node->prev = prev_node;

    browser->current_tab = prev_node->tab; // setez tabul curent la tabul urmator

    free(current->tab);
    free(current);
}

void open_tab(struct browser *browser, int id) {
    struct tab_node *current = browser->tabs->sentinel->next;
     while(current->tab->id != id) { //ma plimba pe lista pana ajung la santinela dupa ma opresc
        if (current->tab->id == -1) { //verific daca este santinela si daca este ies cu eroare
            fprintf(stdout, "403 Forbidden\n");
            return;
        }
        current = current->next;
     }
     browser->current_tab = current->tab;
}

void open_next(struct browser *browser) {
    struct tab_node *current = browser->tabs->sentinel->next;
    while(current->tab->id != browser->current_tab->id) {//vreau sa ajung la tabul curent
        current = current->next;
    }
    if (current->next == browser->tabs->sentinel){
        browser->current_tab = current->next->next->tab; // am trecut la urmatorul tab din lista
    }else {
        browser->current_tab = current->next->tab; // am trecut la urmatorul tab din lista
    }
}

void open_prev(struct browser *browser) {
    struct tab_node *current = browser->tabs->sentinel->next;
    while(current->tab->id != browser->current_tab->id) {
        current = current->next;
    }
    if (current->prev == browser->tabs->sentinel) {
        browser->current_tab = current->prev->prev->tab;
    } else {
        browser->current_tab = current->prev->tab;
    }
}


void print_history(struct browser *browser, int id)
{
    struct tab_node *current = browser->tabs->sentinel->next;

    while (current->tab->id != id)
    {
        if (current->tab->id == -1) // verific daca este santinela si daca este ies cu eroare
        {
            fprintf(stdout, "403 Forbidden\n");
            return;
        }
        current = current->next;
    }

    struct stack *print_stack = create_stack();
    struct stack_node *forward_node = current->tab->forwards_stack->top;
    while (forward_node != NULL)
    {
        push_stack(print_stack, forward_node->page);
        forward_node = forward_node->next;
    }

    while (!isEmpty(print_stack))
    {
        struct page *page = pop_stack(print_stack);
        fprintf(stdout, "%s\n", page->url);
    }

    fprintf(stdout, "%s\n", current->tab->current_page->url);

    struct stack_node *backward_node = current->tab->backwards_stack->top;

    while (backward_node != NULL)
    {
        fprintf(stdout, "%s\n", backward_node->page->url);
        backward_node = backward_node->next;
    }
    free_stack(print_stack);
}