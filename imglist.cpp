/**
 *  @file        imglist.cpp
 *  @description Contains partial implementation of ImgList class
 *               for CPSC 221 PA1
 *               Function bodies to be completed by student
 * 
 *  THIS FILE WILL BE SUBMITTED
 */

#include "imglist.h"

#include <math.h> // provides fmax, fmin, and fabs functions

/*********************
* CONSTRUCTORS, ETC. *
*********************/

/**
 * Default constructor. Makes an empty list
 */
ImgList::ImgList() {
    // set appropriate values for all member attributes here
    northwest = NULL;
    southeast = NULL;
	// make sense that an empty list would have the head and tail point to NULL
}

/**
 * Creates a list from image data
 * @pre img has dimensions of at least 1x1
 */
ImgList::ImgList(PNG& img) {
    // build the linked node structure and set the member attributes appropriately
    //create first node

    RGBAPixel* firstPixel = img.getPixel(0, 0);

    ImgNode* firstImgNode = new ImgNode();
    firstImgNode -> colour = *firstPixel;

    // point northwest to first node
    northwest = firstImgNode;

  for (int x = 0; x < img.width(); x++) {
    ImgNode* leftTop = firstImgNode;
        for(int i = 0; i < x-1; i++){
            leftTop = leftTop -> east;
        }
        ImgNode* above = NULL;
        ImgNode* left = leftTop;

    for (int y = 0; y < img.height(); y++) {
        RGBAPixel* pixel = img.getPixel(x, y);
        ImgNode* curr_imgNode = new ImgNode();
        curr_imgNode -> colour = *pixel;

        if(y != 0){
            curr_imgNode -> north = above;
            above -> south = curr_imgNode;
        }

        if(x != 0){

            curr_imgNode -> west = left;
            left -> east = curr_imgNode;
        }

        if(x==0 && y==0){
            above = northwest;
        } else {
            above = curr_imgNode;
        }

        if(y < img.height()-1 && x != 0){
            left = left -> south;
        } 

        if(x ==  img.width()-1 && y == img.height() -1){
            southeast = curr_imgNode;
        }

        if(x==0 && y==0){
            delete curr_imgNode;
        } 
    }
  }
}

/************
* ACCESSORS *
************/

/**
 * Returns the horizontal dimension of this list (counted in nodes)
 * Note that every row will contain the same number of nodes, whether or not
 *   the list has been carved.
 * We expect your solution to take linear time in the number of nodes in the
 *   x dimension.
 */
unsigned int ImgList::GetDimensionX() const {
    // replace the following line with your implementation
    int count = 0;
    ImgNode* curr = northwest;

    while(curr != NULL){
        count++;
        curr = curr -> east;
    }
    return count;
}

/**
 * Returns the vertical dimension of the list (counted in nodes)
 * It is useful to know/assume that the grid will never have nodes removed
 *   from the first or last columns. The returned value will thus correspond
 *   to the height of the PNG image from which this list was constructed.
 * We expect your solution to take linear time in the number of nodes in the
 *   y dimension.
 */
unsigned int ImgList::GetDimensionY() const {
    // replace the following line with your implementation
    int count = 0;
    ImgNode* curr = northwest;

    while(curr != NULL){
        count++;
        curr = curr -> south;
    }
    return count;
}

/**
 * Returns the horizontal dimension of the list (counted in original pixels, pre-carving)
 * The returned value will thus correspond to the width of the PNG image from
 *   which this list was constructed.
 * We expect your solution to take linear time in the number of nodes in the
 *   x dimension.
 */
unsigned int ImgList::GetDimensionFullX() const {
    // replace the following line with your implementation
    int count = 0;
    ImgNode* curr = northwest;

    while(curr != NULL){
        count++;
        count = count + curr->skipright;
        curr = curr -> east;
    }
    return count;
}

/**
 * Returns a pointer to the node which best satisfies the specified selection criteria.
 * The first and last nodes in the row cannot be returned.
 * @pre rowstart points to a row with at least 3 physical nodes
 * @pre selectionmode is an integer in the range [0,1]
 * @param rowstart - pointer to the first node in a row
 * @param selectionmode - criterion used for choosing the node to return
 *          0: minimum "brightness" across row, not including extreme left or right nodes
 *          1: node with minimum total of "colour difference" with its left neighbour and with its right neighbour.
 *        In the (likely) case of multiple candidates that best match the criterion,
 *        the left-most node satisfying the criterion (excluding the row's starting node)
 *        will be returned.
 * A note about "brightness" and "colour difference":
 * For PA1, "brightness" will be the sum over the RGB colour channels, multiplied by alpha.
 * "colour difference" between two pixels can be determined
 * using the "distanceTo" function found in RGBAPixel.h.
 */
ImgNode* ImgList::SelectNode(ImgNode* rowstart, int selectionmode) {
    // add your implementation below
    ImgNode* curr = rowstart->east;

    double minBrig = getBrightness(curr);
    double minColourDifference = getColourDifference(curr);
    ImgNode* minAddress= curr;


    if(selectionmode == 0){
        while(curr->east != NULL){
            double curr_brightness = getBrightness(curr);
            if(curr_brightness < minBrig){
                minAddress = curr;
                minBrig = curr_brightness;
            }
            curr = curr-> east;
        }
    } else{
        while(curr->east != NULL){
            double curr_ColourDifference = getColourDifference(curr);
            if(curr_ColourDifference < minColourDifference){
                minAddress = curr;
                minColourDifference = curr_ColourDifference;
            }
            
            curr = curr-> east;
    }

    }
    return minAddress;
}

/**
 * Renders this list's pixel data to a PNG, with or without filling gaps caused by carving.
 * @pre fillmode is an integer in the range of [0,2]
 * @param fillgaps - whether or not to fill gaps caused by carving
 *          false: render one pixel per node, ignores fillmode
 *          true: render the full width of the original image,
 *                filling in missing nodes using fillmode
 * @param fillmode - specifies how to fill gaps
 *          0: solid, uses the same colour as the node at the left of the gap
 *          1: solid, using the averaged values (all channels) of the nodes at the left and right of the gap
 *          2: linear gradient between the colour (all channels) of the nodes at the left and right of the gap
 *             e.g. a gap of width 1 will be coloured with 1/2 of the difference between the left and right nodes
 *             a gap of width 2 will be coloured with 1/3 and 2/3 of the difference
 *             a gap of width 3 will be coloured with 1/4, 2/4, 3/4 of the difference, etc.
 *             Like fillmode 1, use the smaller difference interval for hue,
 *             and the smaller-valued average for diametric hues
 */
PNG ImgList::Render(bool fillgaps, int fillmode) const {
    // Add/complete your implementation below

    int width_partial = GetDimensionX();
    int width_full = GetDimensionFullX();
    int height = GetDimensionY();
    ImgNode* curr;
    ImgNode* curr_row_start = northwest;
    PNG* output;
    RGBAPixel* currOutPixel;
    RGBAPixel curr_colour;
    int curr_skipright;

  
    // Create out.png
    if(!fillgaps){
        output = new PNG(width_partial, height);

        for (unsigned y = 0; y < height; y++) {
            curr = curr_row_start;
            for (unsigned x = 0; x < width_partial; x++) {
                currOutPixel = (*output).getPixel(x, y);

                curr_colour = curr->colour;

                currOutPixel->r = curr_colour.r;
                currOutPixel->g = curr_colour.g;
                currOutPixel->b = curr_colour.b;
                currOutPixel->a = curr_colour.a;

                curr = curr->east; 
            }
            curr_row_start = curr_row_start->south;

        }
    } else {

        output = new PNG(width_full, height);

        for (unsigned y = 0; y < height; y++) {
            curr = curr_row_start;
            for (unsigned x = 0; x < width_full; x++) {
                currOutPixel = (*output).getPixel(x, y);
                curr_colour = curr->colour;
                curr_skipright = curr->skipright;

                currOutPixel->r = curr_colour.r;
                currOutPixel->g = curr_colour.g;
                currOutPixel->b = curr_colour.b;
                currOutPixel->a = curr_colour.a;

                if (curr_skipright > 0){
                    ImgNode* rightOfCurr = curr->east;
                    for(int i = 0 ; i < curr_skipright; i++){
                        x++;
                        currOutPixel = (*output).getPixel(x, y);
                        RGBAPixel rightColour = rightOfCurr->colour;
                        double differenceInR = rightColour.r - curr_colour.r;
                        double differenceInG = rightColour.g - curr_colour.g;
                        double differenceInB = rightColour.b - curr_colour.b;
                        double differenceInA = rightColour.a - curr_colour.a;
                        
                        double fractionDifference = ((double)i+1.0)/((double)curr_skipright+1.0);

                        
                        if(fillmode == 0){
                            currOutPixel->r = curr_colour.r;
                            currOutPixel->g = curr_colour.g;
                            currOutPixel->b = curr_colour.b;
                            currOutPixel->a = curr_colour.a;
                        } else if (fillmode == 1){
                            currOutPixel->r = ((curr_colour.r +rightColour.r)/2.0);
                            currOutPixel->g = ((curr_colour.g +rightColour.g)/2.0);
                            currOutPixel->b = ((curr_colour.b +rightColour.b)/2.0);
                            currOutPixel->a = ((curr_colour.a +rightColour.a)/2.0);
                        } else{
                            currOutPixel->r = (curr_colour.r+ fractionDifference*differenceInR);
                            currOutPixel->g = (curr_colour.g+ fractionDifference*differenceInG);
                            currOutPixel->b = (curr_colour.b+ fractionDifference*differenceInB);
                            currOutPixel->a = (curr_colour.a+ fractionDifference*differenceInA);

                        }
                    }
                }
                curr = curr->east;
            }
            curr_row_start = curr_row_start->south;

        }

    }

    return *output;
}



/************
* MODIFIERS *
************/

/**
 * Removes exactly one node from each row in this list, according to specified criteria.
 * The first and last nodes in any row cannot be carved.
 * @pre this list has at least 3 nodes in each row
 * @pre selectionmode is an integer in the range [0,1]
 * @param selectionmode - see the documentation for the SelectNode function.
 * @param this list has had one node removed from each row. Neighbours of the created
 *       gaps are linked appropriately, and their skip values are updated to reflect
 *       the size of the gap.
 */
void ImgList::Carve(int selectionmode) {
    // add your implementation here
    ImgNode* curr_row_start = northwest;

    ImgNode* selectedNode;
    ImgNode* westNode;
    ImgNode* eastNode;
    ImgNode* northNode;
    ImgNode* southNode;

    while(curr_row_start != NULL){
        selectedNode = SelectNode(curr_row_start, selectionmode);
        westNode = selectedNode->west;
        eastNode = selectedNode->east;
        southNode = selectedNode->south;
        northNode = selectedNode->north;

        unsigned int selected_skipright = selectedNode->skipright;
        unsigned int selected_skipup = selectedNode->skipup;
        unsigned int selected_skipdown = selectedNode->skipdown;
        unsigned int selected_skipleft = selectedNode->skipleft;

        westNode->skipright= westNode->skipright+ 1 + selected_skipright;
        eastNode->skipleft = eastNode->skipleft + 1 + selected_skipleft;

        westNode->east = eastNode;
        eastNode->west = westNode;
        
        if(southNode != NULL){
            southNode -> skipup = southNode -> skipup + 1 + selected_skipup;
            if(northNode != NULL){
                southNode->north = northNode;
            } else {
                southNode->north = NULL;
            }
        }

        if(northNode != NULL){
            northNode -> skipdown = northNode -> skipdown + 1 + selected_skipdown;
            if(southNode != NULL){
                northNode->south = southNode;
            } else {
                northNode->south= NULL;
            }
        }



        delete selectedNode;
        selectedNode = NULL;

        curr_row_start = curr_row_start->south;
    }
	
}

// note that a node on the boundary will never be selected for removal
/**
 * Removes "rounds" number of nodes (up to a maximum of node width - 2) from each row,
 * based on specific selection criteria.
 * Note that this should remove one node from every row, repeated "rounds" times,
 * and NOT remove "rounds" nodes from one row before processing the next row.
 * @pre selectionmode is an integer in the range [0,1]
 * @param rounds - number of nodes to remove from each row
 *        If rounds exceeds node width - 2, then remove only node width - 2 nodes from each row.
 *        i.e. Ensure that the final list has at least two nodes in each row.
 * @post this list has had "rounds" nodes removed from each row. Neighbours of the created
 *       gaps are linked appropriately, and their skip values are updated to reflect
 *       the size of the gap.
 */
void ImgList::Carve(unsigned int rounds, int selectionmode) {
    // add your implementation here
    int listWidth = GetDimensionX();

    if(rounds > listWidth-2){
        rounds = listWidth-2;
    }

    
    while(rounds>0){
        Carve(selectionmode);
        rounds--;
    }	
}


/*
 * Helper function deallocates all heap memory associated with this list,
 * puts this list into an "empty" state. Don't forget to set your member attributes!
 * @post this list has no currently allocated nor leaking heap memory,
 *       member attributes have values consistent with an empty list.
 */
void ImgList::Clear() {
    ImgNode* curr_row_start = northwest;

    while(curr_row_start != NULL){
        
        ImgNode* temp = curr_row_start -> south;
        deleteRow(curr_row_start);
        curr_row_start = temp;
    }
    northwest = NULL;
    southeast =NULL;
}

/**
 * Helper function copies the contents of otherlist and sets this list's attributes appropriately
 * @pre this list is empty
 * @param otherlist - list whose contents will be copied
 * @post this list has contents copied from by physically separate from otherlist
 */
void ImgList::Copy(const ImgList& otherlist) {
    // add your implementation here
    ImgNode* curr_column_start = otherlist.northwest->east;
    ImgNode* prevCopyColumn = copyColumn(otherlist.northwest, false);
    ImgNode* curr_copy_column;
    northwest = prevCopyColumn;

    while(curr_column_start != NULL){

        if(curr_column_start->east != NULL){
            curr_copy_column = copyColumn(curr_column_start,false);
        } else{
            curr_copy_column = copyColumn(curr_column_start,true);
        }
        linkTwoColumn(prevCopyColumn, curr_copy_column);

        prevCopyColumn = curr_column_start;
        curr_column_start = curr_column_start->east;
    }
	
}

/*************************************************************************************************
* IF YOU DEFINED YOUR OWN PRIVATE FUNCTIONS IN imglist-private.h, YOU MAY ADD YOUR IMPLEMENTATIONS BELOW *
*************************************************************************************************/

