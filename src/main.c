/*DIEACONU ROBERT CRISTIAN - 324 CD*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/page.h"
#include "../include/tab.h"
#include "../include/browser.h"



void execute(struct browser *browser, struct page **list_page, int nr_of_pages, int nr_of_op)
{
    int last_id = 0, open_tab_id, open_page_id, print_history_id;
    char operation[15];
    struct tab *new_tab = (struct tab *)malloc(sizeof(struct tab));

    for (int i = 0; i < nr_of_op; i++)
    {
        fscanf(stdin, "%s", operation);
        fgetc(stdin);
        if (strcmp(operation, "PRINT") == 0)
        {
            print(browser);
        }
        else if (strcmp(operation, "NEW_TAB") == 0)
        {
            new_tab = create_tab(last_id + 1);
            last_id++;
            add_tab(browser, new_tab);
        }
        else if (strcmp(operation, "CLOSE") == 0)
        {
            close_tab(browser, browser->current_tab->id);
        }
        else if (strcmp(operation, "OPEN") == 0)
        {
            fscanf(stdin, "%d", &open_tab_id);
            open_tab(browser, open_tab_id);
        }
        else if (strcmp(operation, "NEXT") == 0)
        {
            open_next(browser);
        }
        else if (strcmp(operation, "PREV") == 0)
        {
            open_prev(browser);
        }
        else if (strcmp(operation, "PAGE") == 0)
        {
            fscanf(stdin, "%d", &open_page_id);
            open_page(browser->current_tab, list_page, nr_of_pages, open_page_id);
        }
        else if (strcmp(operation, "PRINT_HISTORY") == 0) 
        {
            fscanf(stdin, "%d", &print_history_id);
            print_history(browser, print_history_id);
        }
        else if (strcmp(operation, "BACKWARD") == 0)
        {
            backward(browser->current_tab);
        }
        else if (strcmp(operation, "FORWARD") == 0)
        {
            forward(browser->current_tab);
        }

    }
}

void read_pages(struct page **list_page, int nr_of_pages)
{
    int page_id;
    char url[50], description[1000];

    for (int i = 0; i < nr_of_pages; i++)
    {
        fscanf(stdin, "%d", &page_id);
        fgetc(stdin);
        fgets(url, sizeof(url), stdin);
        url[strcspn(url, "\n")] = '\0';
        fgets(description, sizeof(description), stdin);
        description[strcspn(description, "\n")] = '\0';

        list_page[i] = create_page(page_id, url, description);
    }
}

int main()
{
    int nr_of_pages, nr_of_op;

    struct browser *browser = create_browser();

    fscanf(stdin, "%d", &nr_of_pages);

    struct page **list_page = (struct page **)malloc(nr_of_pages * sizeof(struct page *));
    for (int i = 0; i < nr_of_pages; i++)
    {
        list_page[i] = (struct page *)malloc(sizeof(struct page));
    }

    read_pages(list_page, nr_of_pages);

    fscanf(stdin, "%d", &nr_of_op);

    execute(browser, list_page, nr_of_pages, nr_of_op);

    for (int i = 0; i < nr_of_pages; i++)
    {
        free(list_page[i]);
    }

    free(list_page);

    return 0;
}