/**
 *  @file        imglist-private.h
 *  @description Student-defined functions of ImgList class, for CPSC 221 PA1
 *
 *  THIS FILE WILL BE SUBMITTED.
 *  YOU MAY ADD YOUR OWN PRIVATE MEMBER FUNCTION DECLARATIONS HERE.
 *  IF YOU DO NOT HAVE FUNCTIONS TO ADD, LEAVE THIS BLANK
 */

/**************************************/
/* ADD YOUR PRIVATE DECLARATIONS HERE */
/**************************************/

double getBrightness(ImgNode* node) {

    double rgbSum = ((node->colour.r)+(node->colour.g)+(node->colour.b));
    double brightness = rgbSum*((node->colour.a));

    return brightness;
}

double getColourDifference(ImgNode* node){
    RGBAPixel west_colour = node->west->colour;
    RGBAPixel east_colour = node->east->colour;
    RGBAPixel curr_colour = node->colour;

    return curr_colour.distanceTo(east_colour) +curr_colour.distanceTo(west_colour);
}

//delete everything in the row
void deleteRow(ImgNode* node){
    ImgNode* curr = node;

    while(curr != NULL){
        ImgNode* temp = curr->east;
        delete curr;
        curr = temp;
    }
}


ImgNode* copyColumn(ImgNode* node, bool mode){
    ImgNode* curr = node;
    ImgNode* above = NULL;
    ImgNode* curr_copy = NULL;
    ImgNode* firstCopyNode = NULL;



    while(curr != NULL){
        curr_copy = new ImgNode(); 
        curr_copy->colour = curr->colour;
        curr_copy->skipdown = curr->skipdown;
        curr_copy->skipleft = curr->skipleft;
        curr_copy->skipright = curr->skipright;
        curr_copy->skipup = curr->skipup;

        if(above != NULL){
            curr_copy->north = above;
            above->south = curr_copy;
        } else{
            firstCopyNode = curr_copy;
        }

        if(mode && curr->south){
            southeast = curr_copy;
        }

        above = curr_copy;
        curr = curr -> south;
    }

    return firstCopyNode;

}


void linkTwoColumn(ImgNode* prevNode, ImgNode* node){
    ImgNode* prev_curr = prevNode;
    ImgNode* curr = node;

    while(curr != NULL && prev_curr != NULL){

        prev_curr->east = curr;
        curr->west = prev_curr;


        curr = curr->south;
        prev_curr = prev_curr->south;
    }


}

