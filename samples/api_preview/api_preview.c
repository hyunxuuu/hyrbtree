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
main(void)
{
    int ret;
    struct uobj_t *exist_uobj;
    struct uobj_t *find_uobj;
    int find_elem;
    
    struct uobj_t uobj1 = {0};
    struct uobj_t uobj2 = {0};
    struct hy_rbtree_t rbtree = {0};

    ret = hy_rbtree_init(&rbtree, uobj_get_rbnode, uobj_get_rbelem, uobj_cmp_rbelem);
    if (ret != 0) {
        printf("\n init error! ret:%d\n", ret);
        goto run_failed;
    }

    uobj1.rbelem = 1;
    ret = hy_rbtree_insert(&rbtree, &uobj1, (void **)&exist_uobj);
    if (ret != 0) {
        printf("\n insert error! ret:%d\n", ret);
        goto run_failed;
    }
    
    find_elem = 1;
    ret = hy_rbtree_find(&rbtree, &find_elem, (void **)&find_uobj);
    if (ret != 0) {
        printf("\n find error! ret:%d\n", ret);
        goto run_failed;
    }
    else {
        printf("find uobj elem:%d\n", find_uobj->rbelem);
    }

    uobj2.rbelem = 1;
    ret = hy_rbtree_replace(&rbtree, &uobj1, &uobj2);
    if (ret != 0) {
        printf("\n replace error! ret:%d\n", ret);
        goto run_failed;
    }

    ret = hy_rbtree_check(&rbtree);
    if (ret != 0) {
        printf("\n check error! ret:%d\n", ret);
        goto run_failed;
    }

    ret = hy_rbtree_delete(&rbtree, &uobj2);
    if (ret != 0) {
        printf("\n delete error! ret:%d\n", ret);
        goto run_failed;
    }

    printf("\n=== SUCCESS! ===\n");

    return 0;
    
    run_failed:
    printf("\n=== FAILED! ===\n");
    
    return -1;
}
