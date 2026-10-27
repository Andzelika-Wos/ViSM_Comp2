#include "ObjMesh.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <QDebug>
#include <QVector3D>

ObjMesh::ObjMesh(const std::string& filename)
{
    if (!readObjFile(filename))  //If file not read, just make a triangle
    {
        mVertices.push_back(Vertex{ -0.5f,   0.0f,  0.0f,   1.0f, 0.0f, 0.0f, 0.0f, 0.0f });
        mVertices.push_back(Vertex{ -0.5f,   -0.5f,  0.0f,   0.0f, 1.0f, 0.0f, 0.0f, 0.0f });
        mVertices.push_back(Vertex{ 0.0f,   0.0f,  0.0f,   0.0f, 0.0f, 1.0f, 0.0f, 0.0f });
        qDebug("Made you a triangle instead...");
    }

    mMatrix.translate(1.f, 0, 0);
}

bool ObjMesh::readObjFile(const std::string& filename)
{

    qDebug() << "Reading " << filename.c_str();
    std::ifstream fileIn;
    fileIn.open(filename, std::ifstream::in);
    if (!fileIn)
    {
        qDebug() << "ERROR: Could not open file for reading: " << filename.c_str();
        return false;
    }
    //One line at a time-variable
    std::string oneLine{};
    //One word at a time-variable
    std::string oneWord{};

    // temp variables to store the data from the file
    std::vector<QVector3D> tempVertecies;
    std::vector<QVector3D> tempNormals;
    std::vector<QVector2D> tempUVs;

    // Varible for constructing the indices vector
    // All obj files use indices
    unsigned int temp_index = 0;

    //Reading one line at a time from file to oneLine
    while (std::getline(fileIn, oneLine))
    {
        //Doing a trick to get one word at a time
        std::stringstream sStream;
        //Pushing line into stream
        sStream << oneLine;
        //Streaming one word out of line
        oneWord = ""; //resetting the value or else the last value might survive!
        sStream >> oneWord;

        if (oneWord == "#")
        {
            //Ignore this line
            //qDebug() << "Line is comment "  << QString::fromStdString(oneWord);
            continue;
        }
        if (oneWord == "")
        {
            //Ignore this line
            //qDebug() << "Line is blank ";
            continue;
        }
        if (oneWord == "v")
        {
            //qDebug() << "Line is vertex "  << QString::fromStdString(oneWord) << " ";
            QVector3D tempVertex;
            sStream >> oneWord;
            tempVertex.setX(std::stof(oneWord));
            sStream >> oneWord;
            tempVertex.setY(std::stof(oneWord));
            sStream >> oneWord;
            tempVertex.setZ(std::stof(oneWord));

            //Vertex made - pushing it into vertex-vector
            tempVertecies.push_back(tempVertex);

            continue;   //jump out of the while loop
        }
        if (oneWord == "vt")
        {
            //qDebug() << "Line is UV-coordinate "  << QString::fromStdString(oneWord) << " ";
            QVector2D tempUV;
            sStream >> oneWord;
            tempUV.setX(std::stof(oneWord));
            sStream >> oneWord;
            tempUV.setY(std::stof(oneWord));

            //UV made - pushing it into UV-vector
            tempUVs.push_back(tempUV);

            continue;
        }
        if (oneWord == "vn")
        {
            //qDebug() << "Line is normal "  << QString::fromStdString(oneWord) << " ";
            QVector3D tempNormal;
            sStream >> oneWord;
            tempNormal.setX(std::stof(oneWord));
            sStream >> oneWord;
            tempNormal.setY(std::stof(oneWord));
            sStream >> oneWord;
            tempNormal.setZ(std::stof(oneWord));

            //Vertex made - pushing it into vertex-vector
            tempNormals.push_back(tempNormal);
            continue;
        }
        if (oneWord == "f")
        {
            for (int i = 0; i < 3; i++)
            {
                sStream >> oneWord;
                std::stringstream tempWord(oneWord);
                std::string segment;
                std::vector<std::string> segmentArray;

                while (std::getline(tempWord, segment, '/'))
                {
                    segmentArray.push_back(segment);
                }

                // 1. Get vertex index (OBJ is 1-indexed, C++ vectors are 0-indexed)
                int vertexIndex = std::stoi(segmentArray[0]) - 1;

                // 2. Extract UV or Normal if they exist, otherwise use defaults
                QVector2D uv(0.0f, 0.0f);
                QVector3D normal(0.0f, 0.0f, 1.0f);

                if (segmentArray.size() > 1 && !segmentArray[1].empty()) {
                    int uvIndex = std::stoi(segmentArray[1]) - 1;
                    if (uvIndex >= 0 && uvIndex < tempUVs.size())
                        uv = tempUVs[uvIndex];
                }

                if (segmentArray.size() > 2 && !segmentArray[2].empty()) {
                    int normalIndex = std::stoi(segmentArray[2]) - 1;
                    if (normalIndex >= 0 && normalIndex < tempNormals.size())
                        normal = tempNormals[normalIndex];
                }

                // 3. Build final vertex and add to mVertices
                if (vertexIndex >= 0 && vertexIndex < tempVertecies.size())
                {
                    Vertex tempVert(tempVertecies[vertexIndex], normal, uv);
                    mVertices.push_back(tempVert);
                    mIndices.push_back(temp_index++);
                }
            }
            drawType = 1; // 0 = Triangle pipeline (mPipeline1)
            continue;
        }
    }

    // beeing a nice boy and closing the file after use
    fileIn.close();

    qDebug() << filename.c_str() << " successfully loaded";

    return true;
}

