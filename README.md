# hyrbtree

-**English**- | [中文](./docs/README_zh.md)

[![](https://img.shields.io/badge/License-MIT-green.svg)](../LICENSE)
[![](https://img.shields.io/badge/dependencies-none-brightgreen.svg)](#)

## *Introduction*
`hyrbtree` is a Red-Black Tree implemented in `C`. It is standalone, core-complete, and comes with built-in property validation.

## *Features*
* Property Validation: The correctness of the Red-Black Tree implementation does not rely on reasoning, design, or deduction. Instead, it is decided by static Red-Black Tree property validation functions.
* Cost-Effectiveness: A self-balancing binary search tree is delivered with minimal information collection. Users do not need to be aware of the tree's self-balancing operations.
* External Dependencies: Only depends on `stdint.h` and `stddef.h` for word-length types and the `NULL` keyword.

## *Quick Start*

### Step 1 - Define Your Object
```C
struct uobj_t
{
    int rbelem;                 // Object element
    struct hy_rbnode_t rbnode;  // Red-Black node

    // ...
};
```

### Step 2 - Collect Necessary Information
```C
struct hy_rbnode_t
*uobj_get_rbnode(void *uobj)    // Get Red-Black node
{
    return &((struct uobj_t *)uobj)->rbnode;
}

void
*uobj_get_rbelem(void *uobj)    // Get object element
{
    return &((struct uobj_t *)uobj)->rbelem;
}

int
uobj_cmp_rbelem(void *rbelem1, void *rbelem2)   // Compare object elements
{
    if (*(int *)rbelem1 < *(int *)rbelem2) {
        return -1;                              // Return negative - insert into left child
    }
    else if (*(int *)rbelem1 > *(int *)rbelem2) {
        return 1;                               // Return positive - insert into right child
    }
    return 0;                                   // Elements are equal
}
```

### Step 3 - Library Usage (See sample/api_preview for details)
```C
int main(void)
{
    int ret;
    struct uobj_t *exist_uobj;
    struct uobj_t *find_uobj;
    int find_elem;
    
    // Zero initialization
    struct uobj_t uobj1 = {0};
    struct uobj_t uobj2 = {0};
    struct hy_rbtree_t rbtree = {0};

    // Initialize the tree
    ret = hy_rbtree_init(&rbtree, uobj_get_rbnode, uobj_get_rbelem, uobj_cmp_rbelem);

    // Insert node
    uobj1.rbelem = 1;
    ret = hy_rbtree_insert(&rbtree, &uobj1, (void **)&exist_uobj);
    
    // Find node
    find_elem = 1;
    ret = hy_rbtree_find(&rbtree, &find_elem, (void **)&find_uobj);

    // Replace node
    uobj2.rbelem = 1;
    ret = hy_rbtree_replace(&rbtree, &uobj1, &uobj2);

    // Check properties
    ret = hy_rbtree_check(&rbtree);

    // Delete node
    ret = hy_rbtree_delete(&rbtree, &uobj2);
}
```

## *Extensions*

### One Object. Three Indexes. Three Types. Three Comparisons.
```C
struct uobj_t
{
    char name[20];                      // Object element 1 - Name
    struct hy_rbnode_t name_rbnode;     // Red-Black node 1 - Name

    int age;                            // Object element 2 - Age
    struct hy_rbnode_t age_rbnode;      // Red-Black node 2 - Age

    float height;                       // Object element 3 - Height
    struct hy_rbnode_t height_rbnode;   // Red-Black node 3 - Height

    // ...
};

struct hy_rbnode_t
*uobj_get_name_rbnode(void *node)               // Get Red-Black node 1 - Name
{
    return &((struct uobj_t *)node)->name_rbnode;
}

void
*uobj_get_name(void *node)                      // Get object element 1 - Name
{
    return &((struct uobj_t *)node)->name;
}

int
uobj_cmp_name(void *rbelem1, void *rbelem2)     // Compare object element 1 - Name
{
    return strcmp((char *)rbelem1, (char *)rbelem2);
}

// ...
```

### Custom Search Function - (Path: samples/custom_search)
```C
int
find_nearby_uobj(struct hy_rbtree_t *tree, void *elem, void **nearby_uobj)
{
    void *cur_elem;
    int cmp_result;
    
    // Start from the root node
    struct hy_rbnode_t *cur_node = tree->root;

    // Return NULL by default
    *nearby_uobj = NULL;
    
    // Sentinel (nil) node check
    while (cur_node != &tree->nil) {

        // HY_RBNODE_GET_UOBJ(cur_node) - Get current object
        *nearby_uobj = HY_RBNODE_GET_UOBJ(cur_node);

        // tree->get_rbelem(...) - Get current element
        cur_elem = tree->get_rbelem(*nearby_uobj);

        // tree->cmp_rbelem(...) - Compare elements
        cmp_result = tree->cmp_rbelem(elem, cur_elem);

        // Evaluate comparison result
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
```

## *Notes*

### This library makes the following trade-offs. Please keep them in mind during use:

1. No undefined behavior checks on parameters
    * Rationale: Checking for `NULL` pointers and dirty data has a low return on investment.
    * **Action: Ensure `rbtree` and `rbnode` are zero-initialized upon declaration.**

2. No cleanup of dirty data during library runtime
    * Rationale: Users should manage tree nodes through the Red-Black Tree interface rather than directly through user objects.
    * **Action: Do not access Red-Black nodes directly on user objects.**

### This library recommends operating under the following constraints:

1. Access library members using standard methods
    * Reason: Some library members carry multiple semantics.
    * Recommendation: **Refer to the Extensions and Examples to learn the standard ways to access library members.**

### This library defines the following error return codes. Please keep them in mind during use:

| Error Code | Description | Remarks |
| :-: | :-: | :-: |
| -1 | Root node is not NULL | Tree object is not initialized |
| -2 | Element to insert already exists | `*exist_uobj` returns the existing object in the tree |
| -3 | Node to insert is not NULL | Object to insert is not initialized |
| -4 | Object to delete does not belong to this tree | Incorrect tree object may have been passed |
| -5 | Old object does not belong to this tree | Incorrect tree object may have been passed |
| -6 | New object node is not NULL | New object is not initialized |
| -7 | New and old elements are not equal | Replacement is only allowed for objects with the same key |
| -8 | Root node is not black | Violates the "root is black" property |
| -9 | Sentinel node is not black | Violates the "leaves are black" property |
| -10 | Red node has a red child | Violates the "no adjacent red nodes" property |
| -11 | Parent-child pointer mismatch | Node links were corrupted externally |
| -12 | In-order traversal is not strictly increasing | Violates the "BST ordering" property |
| -13 | Black-height mismatch between left and right subtrees | Violates the "equal black-height" property |
| -14 | Target element not found | `*find_uobj` is set to `NULL` |

## *License*
This project is licensed under the [MIT License](./LICENSE).
