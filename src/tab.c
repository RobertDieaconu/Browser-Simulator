/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "browser.h"
#include "tab.h"
#include "page.h"

int isEmpty(struct stack *stack) // aici avem functia care verifica daca un tab este gol
{
    return stack->top == NULL;
}

struct stack *create_stack() {
    struct stack *new_stack = (struct stack *)malloc(sizeof(struct stack));
    new_stack->top = NULL;

    return new_stack;
}

void push_stack(struct stack *stack, struct page *page) // aici avem functia de push pstiva unui tab a unei pagini deschisa in acesta
{
    struct stack_node *new_stackNode = (struct stack_node *)malloc(sizeof(struct stack_node));

    new_stackNode->page = page;
    new_stackNode->next = stack->top;
    stack->top = new_stackNode;
}

struct page *pop_stack(struct stack *stack)
{
    if (isEmpty(stack)) // aici avem functia de pop a unui tab a unei pagini deschisa in acesta
    {
        printf("Stack is empty\n");
        return NULL;
    }

    struct stack_node *top_node = stack->top;
    struct page *top_page = top_node->page;
    stack->top = top_node->next;
    free(top_node);

    return top_page;
}

void free_stack(struct stack *stack) {
    while(!isEmpty(stack)) {
        struct page *page = pop_stack(stack);
        free(page);
    }
    free(stack);
}

struct tab *create_tab(int id) {
    struct tab *new_tab = (struct tab *)malloc(sizeof(struct tab));
    new_tab->id = id;
    new_tab->current_page = create_page(0, "https://acs.pub.ro/", "Computer Science");
    new_tab->backwards_stack = create_stack();
    new_tab->forwards_stack = create_stack();

    return new_tab;
}


void open_page(struct tab *tab, struct page **list_page, int nr_pages, int id)
{
    for (int i = 0; i < nr_pages; i++)
    {
        if (list_page[i] != NULL && list_page[i]->id == id)
        {
            if (tab->current_page != NULL) {
            push_stack(tab->backwards_stack, tab->current_page);
            }
            tab->current_page = create_page(list_page[i]->id, list_page[i]->url, list_page[i]->description);
            free_stack(tab->forwards_stack);
            tab->forwards_stack = create_stack();
            return;
        }
    }
    fprintf(stdout, "403 Forbidden\n");

}

void backward(struct tab *tab) {
    if (tab->backwards_stack->top == NULL) {
        fprintf(stdout, "403 Forbidden\n");
        return;
    }
    push_stack(tab->forwards_stack, tab->current_page);
    tab->current_page = pop_stack(tab->backwards_stack);
}

void forward(struct tab *tab) {
    if (tab->forwards_stack->top == NULL) {
        printf("403 Forbidden\n");
        return;
    }
    push_stack(tab->backwards_stack, tab->current_page);
    tab->current_page = pop_stack(tab->forwards_stack);
}