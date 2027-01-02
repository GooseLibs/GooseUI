#include "GooseUI/graphics/layout.h"


namespace GooseUI // Public
{
    void layout::getInitalOffsets(int (&edgeDistanceArray)[4], int windowWidth, int windowHeight, int X, int Y, int width, int height)
    {
        edgeDistanceArray[0] = windowWidth - (X + width); // RIGHT
        if(edgeDistanceArray[0] < 0) { edgeDistanceArray[0] = -edgeDistanceArray[0]; }
    
        edgeDistanceArray[1] = X; // LEFT
        if(edgeDistanceArray[1] < 0) { edgeDistanceArray[1] = -edgeDistanceArray[1]; }
    
        edgeDistanceArray[2] = windowHeight - (Y + height); // BOTTOM
        if(edgeDistanceArray[2] < 0) { edgeDistanceArray[2] = -edgeDistanceArray[2]; }
    
        edgeDistanceArray[3] = Y; // TOP
        if(edgeDistanceArray[3] < 0) { edgeDistanceArray[3] = -edgeDistanceArray[3]; }
    }

    void layout::calcBitmapTextLayout(int widgetWidth, int widgetHeight, float &scale, int &textWidth, int &textHeight)
    {
        scale = widgetHeight / textHeight;
        if((textWidth * scale) > widgetWidth){ scale *= (float)widgetWidth / (textWidth * scale); } // Clamp
        
        textWidth = (int)(textWidth * scale);
        textHeight = (int)(textHeight * scale);
    }

    void layout::calcWidgetLayout(bool calulateWithPos, scale scaleMode, int alignments, restraints restraints, int *edgeDistanceArray, int windowWidth, int windowHeight, int windowX, int windowY, int &X, int &Y, int &width, int &height)
    {
        // Determine scaleing
        bool doVerticalScaleing = false, doHorizontalScaleing = false;
        if(scaleMode & scale::SCALE_HORIZONTAL) { doHorizontalScaleing = true; }
        if(scaleMode & scale::SCALE_VERTICAL) { doVerticalScaleing = true; }
        if(scaleMode & scale::SCALE_ALL) { doHorizontalScaleing = true; doVerticalScaleing = true; }

        // With Scale - Left/Right/Top/Bottem
        if((alignments & alignment::ALIGN_LEFT) && (alignments & alignment::ALIGN_RIGHT) && doHorizontalScaleing) 
            { X = edgeDistanceArray[1]; width  = windowWidth - edgeDistanceArray[1] - edgeDistanceArray[0]; }
        if((alignments & alignment::ALIGN_BOTTOM) && (alignments & alignment::ALIGN_TOP) && doVerticalScaleing)
            { Y = edgeDistanceArray[3]; height = windowHeight - edgeDistanceArray[3] - edgeDistanceArray[2]; }

        // No Scale - Left/Right
        if(!calulateWithPos)
        {
            if((alignments & alignment::ALIGN_RIGHT) && !(alignments & alignment::ALIGN_LEFT) && !doHorizontalScaleing)
                { X = windowWidth - edgeDistanceArray[0] - width; }
            if((alignments & alignment::ALIGN_RIGHT) && (alignments & alignment::ALIGN_LEFT) && !doHorizontalScaleing)
                { X = edgeDistanceArray[1] + ((windowWidth - edgeDistanceArray[1] - edgeDistanceArray[0] - width) / 2); }
        }else 
        {
            // Add WindowPos to fix alignment
            if((alignments & alignment::ALIGN_RIGHT) && !(alignments & alignment::ALIGN_LEFT) && !doHorizontalScaleing)
                { X = windowX + windowWidth - edgeDistanceArray[0] - width; }
            if((alignments & alignment::ALIGN_RIGHT) && (alignments & alignment::ALIGN_LEFT) && !doHorizontalScaleing)
                { X = windowX + edgeDistanceArray[1] + ((windowWidth - edgeDistanceArray[1] - edgeDistanceArray[0] - width) / 2); }
        }

        // No Scale - Top/Bottom
        if(!calulateWithPos)
        {
            if((alignments & alignment::ALIGN_BOTTOM) && !(alignments & alignment::ALIGN_TOP) && !doVerticalScaleing)
                { Y = windowHeight - edgeDistanceArray[2] - height; }
            if((alignments & alignment::ALIGN_BOTTOM) && (alignments & alignment::ALIGN_TOP) && !doVerticalScaleing)
                { Y = edgeDistanceArray[3] + ((windowHeight - edgeDistanceArray[3] - edgeDistanceArray[2] - height) / 2); }
        }else 
        {
            // Add WindowPos to fix alignment
            if((alignments & alignment::ALIGN_BOTTOM) && !(alignments & alignment::ALIGN_TOP) && !doVerticalScaleing)
                { Y = windowY + windowHeight - edgeDistanceArray[2] - height; }
            if((alignments & alignment::ALIGN_BOTTOM) && (alignments & alignment::ALIGN_TOP) && !doVerticalScaleing)
                { Y = windowY + edgeDistanceArray[3] + ((windowHeight - edgeDistanceArray[3] - edgeDistanceArray[2] - height) / 2); }
        }

        // Clamps - For size, when the clamp is 0 the clamp is disabled and we default to 0
        if(restraints.minWidth > 0 && width < restraints.minWidth) { width = restraints.minWidth; }
        if(restraints.maxWidth > 0 && width > restraints.maxWidth) { width = restraints.maxWidth; }
        if(restraints.minHeight > 0 && height < restraints.minHeight) { height = restraints.minHeight; }
        if(restraints.maxHeight > 0 && height > restraints.maxHeight) { height = restraints.maxHeight; }
        
        // Clamps - For pos
        if(restraints.minX > 0 && X < restraints.minX) { X = restraints.minX; }
        if(restraints.maxX > 0 && X > restraints.minX) { X = restraints.maxX; }
        if(restraints.minY > 0 && Y < restraints.minX) { Y = restraints.minY; }
        if(restraints.maxY > 0 && Y > restraints.minX) { Y = restraints.maxY; }
        
        // Default Clamps - Don't go lower then zero ever
        if(X <= 0) { X = 0; }
        if(Y <= 0) { Y = 0; }
        if(height < 0) { height = 0; }
        if(width < 0) { width = 0; } 
    }
}