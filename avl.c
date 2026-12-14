// Anders Adolfsson & Oliver Jansson
//=============================================================================
// avl.c - AVL-tree based on binary search tree (bst.h/bst.c)
//=============================================================================
#include "avl.h"
#define DEBUG 0
//=============================================================================
// local prototypes
//-----------------------------------------------------------------------------
static AVL srr(AVL T);
static AVL slr(AVL T);
static AVL drr(AVL T);
static AVL dlr(AVL T);
//=============================================================================
// Public functions, exported via .h-file
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// avl_add: adds the value val to AVL T in a balanced fashion
//-----------------------------------------------------------------------------
AVL avl_add(AVL T, int val)
{
	if(DEBUG)printf("avl_add (%d)\n",val);
	
	return balance(bst_add(T, val));
}
//-----------------------------------------------------------------------------
// avl_rem: removes the value val from AVL T in a balanced fashion
//-----------------------------------------------------------------------------
AVL avl_rem(AVL T, int val)
{
	if(DEBUG)printf("avl_rem (%d)\n",val);

	return balance(bst_rem(T, val));
}
//-----------------------------------------------------------------------------
// balance: balances the AVL tree T if needed
//-----------------------------------------------------------------------------
AVL balance(AVL T)
{
	AVL LC = get_LC(T);
    AVL RC = get_RC(T);

    int difference = height(LC) - height(RC);

    if (difference > 1)
    {
        if (height(get_LC(LC)) >= height(get_RC(LC)))
		{
			return srr(T);
		}
            
        return drr(T);
    }

    if (difference < -1)
    {
        if (height(get_RC(RC)) >= height(get_LC(RC)))
		{
			return slr(T);
		}

        return dlr(T);
    }

    return T;
}
//=============================================================================
// Private functions, for local use only
//-----------------------------------------------------------------------------
static AVL srr(AVL T)
{
	if(DEBUG)printf("srr\n");

	AVL newroot = get_LC(T);
    AVL middle = get_RC(newroot);

    set_LC(T, middle);
    set_RC(newroot, T);

    return newroot;
}
static AVL slr(AVL T)
{
	if(DEBUG)printf("slr\n");
	
	AVL newroot = get_RC(T);
    AVL middle = get_LC(newroot);

    set_RC(T, middle);
    set_LC(newroot, T);

    return newroot;
}
static AVL drr(AVL T)
{
	if(DEBUG)printf("drr\n");

	set_LC(T, slr(get_LC(T)));
    return srr(T);
}
static AVL dlr(AVL T)
{
	if(DEBUG)printf("dlr\n");
	
	set_RC(T, srr(get_RC(T)));
    return slr(T);
}