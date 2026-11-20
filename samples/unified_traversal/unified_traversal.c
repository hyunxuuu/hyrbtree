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

void 
rbtree_preorder_traversal(struct hy_rbtree_t *tree, struct hy_rbnode_t *rbnode, int depth)
{
    if(rbnode != &tree->nil){
        struct uobj_t *uobj = (struct uobj_t *)(HY_RBNODE_GET_UOBJ(rbnode));

        printf("depth=%d, rbelem=%d", depth, uobj->rbelem);

        if (HY_RBNODE_GET_COLOR(rbnode) == HY_RBNODE_RED) {
            printf(", color=R\n");
        }
        else {
            printf(", color=B\n");
        }

        rbtree_preorder_traversal(tree, rbnode->left, depth + 1);
        rbtree_preorder_traversal(tree, rbnode->right, depth+1);
    }
}

void 
rbtree_inorder_traversal(struct hy_rbtree_t *tree, struct hy_rbnode_t *rbnode, int depth)
{
    if(rbnode != &tree->nil){
        rbtree_inorder_traversal(tree, rbnode->left, depth + 1);

        struct uobj_t *uobj = (struct uobj_t *)(HY_RBNODE_GET_UOBJ(rbnode));

        printf("depth=%d, rbelem=%d", depth, uobj->rbelem);

        if (HY_RBNODE_GET_COLOR(rbnode) == HY_RBNODE_RED) {
            printf(", color=R\n");
        }
        else {
            printf(", color=B\n");
        }

        rbtree_inorder_traversal(tree, rbnode->right, depth+1);
    }
}

void 
rbtree_postorder_traversal(struct hy_rbtree_t *tree, struct hy_rbnode_t *rbnode, int depth)
{
    if(rbnode != &tree->nil){
        rbtree_postorder_traversal(tree, rbnode->left, depth + 1);
        rbtree_postorder_traversal(tree, rbnode->right, depth+1);

        struct uobj_t *uobj = (struct uobj_t *)(HY_RBNODE_GET_UOBJ(rbnode));

        printf("depth=%d, rbelem=%d", depth, uobj->rbelem);

        if (HY_RBNODE_GET_COLOR(rbnode) == HY_RBNODE_RED) {
            printf(", color=R\n");
        }
        else {
            printf(", color=B\n");
        }

    }
}

int
main(void)
{
    int ret;
    int i;
    struct uobj_t *exist_uobj;
    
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
    }

    printf("\n=== PERORDER ===\n");
    rbtree_preorder_traversal(&rbtree, rbtree.root, 0);
    
    printf("\n=== INORDER ===\n");
    rbtree_inorder_traversal(&rbtree, rbtree.root, 0);

    printf("\n=== POSTORDER ===\n");
    rbtree_postorder_traversal(&rbtree, rbtree.root, 0);

    printf("\n=== SUCCESS! ===\n");

    return 0;
    
    run_failed:
    printf("\n=== FAILED! ===\n");
    
    return -1;
}
