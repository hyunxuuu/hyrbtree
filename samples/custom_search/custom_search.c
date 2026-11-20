#include <stdio.h>

#include "hyrbtree.h"

struct uobj_t
{
    int rbelem;
    struct hy_rbnode_t rbnode;
};

struct hy_rbnode_t
*uobj_get_rbnode(void *uobj)
{
    return &((struct uobj_t *)uobj)->rbnode;
}

void
*uobj_get_rbelem(void *uobj)
{
    return &((struct uobj_t *)uobj)->rbelem;
}

int
uobj_cmp_rbelem(void *rbelem1, void *rbelem2)
{
    if (*(int *)rbelem1 < *(int *)rbelem2) {
        return -1;
    }
    else if (*(int *)rbelem1 > *(int *)rbelem2) {
        return 1;
    }
    return 0;
}

int
find_nearby_uobj(struct hy_rbtree_t *tree, void *elem, void **nearby_uobj)
{
    void *cur_elem;
    int cmp_result;
    
    struct hy_rbnode_t *cur_node = tree->root;

    *nearby_uobj = NULL;
    
    while (cur_node != &tree->nil) {
        *nearby_uobj = HY_RBNODE_GET_UOBJ(cur_node);

        cur_elem = tree->get_rbelem(*nearby_uobj);
        
        cmp_result = tree->cmp_rbelem(elem, cur_elem);
        if (cmp_result < 0) {
            cur_node = cur_node->left;
        }
        else if (cmp_result > 0) {
            cur_node = cur_node->right;
        }
        else {
            break;
        }
    }

    return 0;
}

int
main(void)
{
    int ret;
    int i;
    struct uobj_t *exist_uobj;
    struct uobj_t *find_uobj;
    
    struct uobj_t uobj[10] = {0};
    struct hy_rbtree_t rbtree = {0};

    ret = hy_rbtree_init(&rbtree, uobj_get_rbnode, uobj_get_rbelem, uobj_cmp_rbelem);
    if (ret != 0) {
        printf("\n init error! ret:%d\n", ret);
        goto run_failed;
    }

    for (i = 0; i < 10; i++) {
        uobj[i].rbelem = i;
        ret = hy_rbtree_insert(&rbtree, &uobj[i], (void **)&exist_uobj);
        if (ret != 0) {
            printf("\n insert error! ret:%d\n", ret);
            goto run_failed;
        }

        find_nearby_uobj(&rbtree, &uobj[i].rbelem, (void **)&find_uobj);
        if (find_uobj != &uobj[i]) {
            printf("\n find_uobj != ins uobj\n");
            goto run_failed;
        }
    }

    printf("\n=== SUCCESS! ===\n");

    return 0;
    
    run_failed:
    printf("\n=== FAILED! ===\n");
    
    return -1;
}
