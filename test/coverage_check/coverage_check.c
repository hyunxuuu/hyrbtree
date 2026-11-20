#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "hyrbtree.h"

struct uobj_t
{
    int rbelem;
    struct hy_rbnode_t rbnode;
    struct hy_rbnode_t rbnode_bak;
    struct uobj_t *next_uobj;
};

struct hy_rbnode_t
*uobj_get_rbnode(void *uobj)
{
    return &((struct uobj_t *)uobj)->rbnode;
}

struct hy_rbnode_t
*uobj_get_rbnode_bak(void *uobj)
{
    return &((struct uobj_t *)uobj)->rbnode_bak;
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
rbtree_inorder_traversal(struct hy_rbtree_t *tree, struct hy_rbnode_t *rbnode, int depth)
{
    if(rbnode != &tree->nil){
        rbtree_inorder_traversal(tree, rbnode->left, depth + 1);

        struct uobj_t *uobj = (struct uobj_t *)(HY_RBNODE_GET_UOBJ(rbnode));

        printf("depth=%d, rbelem=%d", depth, uobj->rbelem);

        if (HY_RBNODE_GET_COLOR(rbnode) == HY_RBNODE_RED) {
            printf(", color=R");
        }
        else {
            printf(", color=B");
        }

        unsigned int repeat = 0;
        while (uobj->next_uobj != NULL) {
            repeat = repeat + 1;
            uobj = uobj->next_uobj;
        }
        if (repeat == 0) {
            printf("\n");
        }
        else {
            printf(", repeat=%u\n", repeat);
        }

        rbtree_inorder_traversal(tree, rbnode->right, depth+1);
    }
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
    unsigned int loop;
    int i;
    int random_num;
    struct uobj_t *ins_uobj;
    struct uobj_t *exist_uobj;
    struct uobj_t *find_uobj;
    struct uobj_t *del_uobj;

    struct hy_rbtree_t rbtree = {0};
    struct hy_rbtree_t rbtree_bak = {0};

    srand((unsigned int)time(NULL));
    
    ret = hy_rbtree_init(&rbtree, uobj_get_rbnode, uobj_get_rbelem, uobj_cmp_rbelem);
    if (ret != 0) {
        printf("\n init error! ret:%d\n", ret);
        goto run_failed;
    }

    ret = hy_rbtree_init(&rbtree_bak, uobj_get_rbnode_bak, uobj_get_rbelem, uobj_cmp_rbelem);
    if (ret != 0) {
        printf("\n init error! ret:%d\n", ret);
        goto run_failed;
    }

    for (loop = 0; loop < 100000; loop++) {
        for (i = 0; i < 64; i++) {
            random_num = rand() % 64;

            ins_uobj = calloc(1, sizeof(struct uobj_t));
            ins_uobj->rbelem = random_num;

            ret = hy_rbtree_insert(&rbtree, ins_uobj, (void **)&exist_uobj);
            if (ret == HY_RBTREE_INSERT_RBELEM_EXISTED) {
                while (exist_uobj->next_uobj != NULL) {
                    exist_uobj = exist_uobj->next_uobj;
                }
                exist_uobj->next_uobj = ins_uobj;
                continue;
            }
            else if (ret != 0) {
                printf("\n insert error! ret:%d, i:%d, rbelem:%d\n", ret, i, ins_uobj->rbelem);
                goto run_failed;
            }

            ret = hy_rbtree_find(&rbtree, &ins_uobj->rbelem, (void **)&find_uobj);
            if (ret != 0) {
                printf("\n find error! ret:%d, i:%d, rbelem:%d\n", ret, i, ins_uobj->rbelem);
                goto run_failed;
            }
            if (find_uobj != ins_uobj) {
                printf("\n find_uobj != ins_uobj, i:%d, rbelem:%d\n", i, ins_uobj->rbelem);
            }

            ret = hy_rbtree_check(&rbtree);
            if (ret != 0) {
                printf("\n insert check error! ret:%d, i:%d, rbelem:%d\n", ret, i, ins_uobj->rbelem);
                goto run_failed;
            }
            hy_rbtree_insert(&rbtree_bak, ins_uobj, (void **)&exist_uobj);
        }

        for (i = 0; i < 64; i++) {
            random_num = rand() % 64;

            find_nearby_uobj(&rbtree, &random_num, (void **)&del_uobj);
            if (del_uobj == NULL) {
                break;
            }
            
            if (del_uobj->next_uobj != NULL) {
                ret = hy_rbtree_replace(&rbtree, del_uobj, del_uobj->next_uobj);
                if (ret != 0) {
                    printf("\n replace error! ret:%d, i:%d, rbelem:%d\n", ret, i, del_uobj->rbelem);
                    goto run_failed;
                }
                hy_rbtree_replace(&rbtree_bak, del_uobj, del_uobj->next_uobj);

                ret = hy_rbtree_check(&rbtree);
                if (ret != 0) {
                    printf("\n replace check error! ret:%d, i:%d, rbelem:%d\n", ret, i, del_uobj->rbelem);
                    goto run_failed;
                }

                free(del_uobj);
                continue;
            }
            
            ret = hy_rbtree_delete(&rbtree, del_uobj);
            if (ret != 0) {
                printf("\n delete error! ret:%d, i:%d, rbelem:%d\n", ret, i, del_uobj->rbelem);
                goto run_failed;
            }
            
            ret = hy_rbtree_check(&rbtree);
            if (ret != 0) {
                printf("\n delete check error! ret:%d, i:%d, rbelem:%d\n", ret, i, del_uobj->rbelem);
                goto run_failed;
            }
            hy_rbtree_delete(&rbtree_bak, del_uobj);

            free(del_uobj);
        }
    }

    printf("\n=== SUCCESS! ===\n");

    return 0;

    run_failed:
    printf("\n=== FAILED! ===\n");

    if (ret != HY_RBTREE_INIT_ROOT_ERROR) {
        printf("\n=== BAK ===\n");
        rbtree_inorder_traversal(&rbtree_bak, rbtree_bak.root, 0);

        printf("\n=== CUR ===\n");
        rbtree_inorder_traversal(&rbtree, rbtree.root, 0);
    }

    return -1;
}
