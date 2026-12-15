#include <fstream>
#include <iostream>

#include "BooleanMatrix.h"

int main()
{
        std::fstream graphFile("graph.txt", std::ios::in);

        uint32_t numVertices = 0;
        uint32_t numEdges = 0;

        graphFile >> numVertices;
        graphFile >> numEdges;

        BooleanMatrix graphMatrix(numVertices, numVertices, false);

        for (uint32_t edgeIndex = 0; edgeIndex < numEdges; edgeIndex++)
        {
            uint32_t edgeStart, edgeEnd;
            graphFile >> edgeStart >> edgeEnd;

            graphMatrix[edgeStart - 1][edgeEnd - 1] = true;
        }

        BooleanVector v0(numVertices, false);
        uint32_t count = 0;

        while (count < numVertices)
        {
            BooleanVector v1 = graphMatrix.getAllRowsDisjunction();
            BooleanVector v2 = (~v1) & (~v0);

            bool step = false;

            for (uint32_t i = 0; i < numVertices; i++)
            {
                if (v2[i])
                {
                    std::cout << i + 1 << std::endl;
                    v0[i] = true;
                    graphMatrix[i].setAll(false);
                    count++;
                    step = true;
                }
            }

            if (!step)
            {
                std::cout << "cycle";
                break;
            }
        }

        std::cout << std::endl;
   

    return 0;
}
