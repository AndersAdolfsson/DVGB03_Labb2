// Anders Adolfsson & Oliver Jansson
//=============================================================================
// bst.c - binary search tree, based on binary tree (bt.h/bt.c)
//=============================================================================
#include "global.h"
#include "bst.h"

//-----------------------------------------------------------------------------
// local function prototypes
//-----------------------------------------------------------------------------
static void _preorder(BST T, int* pos, int* a);
static void _inorder(BST T, int* pos, int* a);
static void _postorder(BST T, int* pos, int* a);
static void _bfs(BST T, int* a, int parentIndex, int maxIndex);
static BST _remove_root(BST T);

//-----------------------------------------------------------------------------
// public functions, exported through bst.h
//-----------------------------------------------------------------------------
// new_BST: creates a new BST
BST new_BST(int val)
{
	return new_BT(val);
}
//-----------------------------------------------------------------------------
// bst_add: adds the value v to the BST T (unless duplicate)
//-----------------------------------------------------------------------------
BST bst_add(BST T, int v)
{
	return	!T ? new_BST(v) : v < get_val(T) 
	? cons(add(get_LC(T), v), T, get_RC(T)) : v > get_val(T)
	? cons(get_LC(T), T, add(get_RC(T), v)) : /* duplicate */ T;
}
//-----------------------------------------------------------------------------
// bst_rem: removes the value val from the BST (if it exists)
//-----------------------------------------------------------------------------
BST bst_rem(BST T, int val)
{
	if (T == NULL)
        return NULL;

    if (val < get_val(T))
        return set_LC(T, rem(get_LC(T), val));

    if (val > get_val(T))
        return set_RC(T, rem(get_RC(T), val));

    return _remove_root(T);
}
//-----------------------------------------------------------------------------
// preorder: puts the BST T values into array a in preorder
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [2,1,3]      / \  --> [2,3]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void preorder(BST T, int* a)
{
	int pos = 0;
	_preorder(T, &pos, a);
}
//-----------------------------------------------------------------------------
// inorder: puts the BST T values into array a in inorder
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [1,2,3]      / \  --> [2,3]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void inorder(BST T, int* a)
{
	int pos = 0;
	_inorder(T, &pos, a);
}
//-----------------------------------------------------------------------------
// postorder: puts the BST T values into array a in postorder
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [1,3,2]      / \  --> [3,2]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void postorder(BST T, int* a)
{
	int pos = 0;
	_postorder(T, &pos, a);
}
//-----------------------------------------------------------------------------
// bfs: puts the BST T values into array a in bfs-order, non-nodes
// are indicated by X, as defined in global.h
//-----------------------------------------------------------------------------
//   2                    2
//  / \	--> [2,1,3]      / \  --> [2,X,3]
// 1  3                 *  3
//-----------------------------------------------------------------------------
void bfs(BST T, int* a, int max)
{
	for(int i = 0; i<max; i++)
	{
		a[i] = X;
	}

	if(T != NULL && max > 0)
	{
		a[0] = get_val(T);
		_bfs(T, a, 0, max-1);
	}
}
//-----------------------------------------------------------------------------
// is_member: checks if value val is member of BST T
//-----------------------------------------------------------------------------
bool is_member(BST T, int val)
{
	if(T == NULL)
		return false;

	const int current = get_val(T);

	if(val == current)
		return true;

	if(val < current)
		return is_member(get_LC(T), val);

	return is_member(get_RC(T), val);
}
//-----------------------------------------------------------------------------
// height: returns height of BST T
//-----------------------------------------------------------------------------
int height(BST T)
{
	if(T == NULL)
		return 0;

	return 1 + fmax(height(get_LC(T)), height(get_RC(T)));
}
//-----------------------------------------------------------------------------
// size: returns size of BST T
//-----------------------------------------------------------------------------
int size(BST T)
{
	if(T == NULL)
		return 0;

	return 1 + size(get_LC(T)) + size(get_RC(T));
}
//-----------------------------------------------------------------------------
// findmin: returns leaf node with smallest value
//-----------------------------------------------------------------------------
BST findmin(BST T)
{
    while (get_LC(T) != NULL)
        T = get_LC(T);

    return T;
}
//-----------------------------------------------------------------------------
// findmax: returns leaf node with largest value
//-----------------------------------------------------------------------------
BST findmax(BST T)
{
    while (get_RC(T) != NULL)
        T = get_RC(T);

    return T;
}
//-----------------------------------------------------------------------------
// private helper functions, not exported
//-----------------------------------------------------------------------------
static void _preorder(BST T, int* pos, int* a)
{
	if (T)
	{
		a[(*pos)++] = get_val(T);
		_preorder(get_LC(T), pos, a);
		_preorder(get_RC(T), pos, a);
	}
}

static void _inorder(BST T, int* pos, int* a)
{
	if(T)
	{
		_inorder(get_LC(T), pos, a);
		a[(*pos)++] = get_val(T);
		_inorder(get_RC(T), pos, a);
	}
}

static void _postorder(BST T, int* pos, int* a)
{
	if(T)
	{
		_postorder(get_LC(T), pos, a);
		_postorder(get_RC(T), pos, a);
		a[(*pos)++] = get_val(T);
	}
}

static void _bfs(BST T, int* a, int parentIndex, int maxIndex)
{
	BT* LC = get_LC(T);
	if(LC != NULL)
	{
		const int LCIndex = parentIndex*2+1;
		if(LCIndex <= maxIndex)
		{
			a[LCIndex] = get_val(LC);
			_bfs(LC, a, LCIndex, maxIndex);
		}
	}

	BT* RC = get_RC(T);
	if(RC != NULL)
	{
		const int RCIndex = parentIndex*2+2;
		if(RCIndex <= maxIndex)
		{
			a[RCIndex] = get_val(RC);
			_bfs(RC, a, RCIndex, maxIndex);
		}
	}
}

static BST _remove_root(BST T)
{
    BST left = get_LC(T);
    BST right = get_RC(T);

    if (left == NULL || right == NULL)
    {
        BST replacement = left != NULL ? left : right;
        free(T);
        return replacement;
    }

    bool use_left = height(left) >= height(right);
    BST replacement = use_left ? findmax(left) : findmin(right);
    int value = get_val(replacement);

    set_val(T, value);

    if (use_left)
        return set_LC(T, rem(left, value));

    return set_RC(T, rem(right, value));
}