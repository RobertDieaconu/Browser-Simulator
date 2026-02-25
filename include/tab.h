/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#ifndef TAB_H
#define TAB_H

#include "page.h"

struct stack_node {
    struct page *page;
    struct stack_node *next;
};

struct stack {
    struct stack_node *top;
};

struct tab {
    int id;
    struct page *current_page;
    struct stack *backwards_stack;
    struct stack *forwards_stack;
};

int isEmpty(struct stack *stack); // aici avem functia care verifica daca un tab este gol
struct stack *create_stack();
void push_stack(struct stack *stack, struct page *page); // aici avem functia de push pstiva unui tab a unei pagini deschisa in acesta
struct page *pop_stack(struct stack *stack);
struct tab *create_tab(int id); // functie de creare a unui tab
void free_stack(struct stack *stack);
void open_page(struct tab *tab, struct page **list_page, int nr_pages, int id);
void backward(struct tab *tab);
void forward(struct tab *tab);
#endif