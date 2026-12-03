#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "akinator.h"
#include "show_tree.h"
#include "get_tree.h"
#include "guess_mode.h"
#include "define_mode.h"
#include "compare_mode.h"
#include "functions_array.h"
#include "my_txSpeak.h"

int main(const int argc, const char* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    tree_error_t error_status = OK;
    tree_t tree = {};
    DUMP_INIT(tree);

    error_status = tree_init(&tree);
    ASSERT(tree, error_status);

    size_t chosen_mode = 0;
    while ((chosen_mode = ask_user_mode()) != 5)
    {
        error_status = get_tree(argv[1], &tree);
        ASSERT(tree, error_status);

        error_status = mode_array[chosen_mode - 1](&tree);
        ASSERT(tree, error_status);

        error_status = save_tree(argv[1], &tree);
        ASSERT(tree, error_status);

        error_status = tree_destroy(&tree, tree.tree_root);
        ASSERT(tree, error_status);

    }

    my_tx_destroy();

    return 0;
}
