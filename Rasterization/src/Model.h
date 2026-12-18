

#include "glm/fwd.hpp"
#include "glm/glm.hpp"
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
struct Vertex {
  glm::vec3 position{0.0f};
  glm::vec2 texCoord{0.0f};
  glm::vec3 normal{0.0f};
};
class Model {

private:
  // Helper to parse a single face token like "1/2/3", "1//3", or "1"

  Vertex parseFaceVertex(const std::string &token,
                         const std::vector<glm::vec3> &positions,
                         const std::vector<glm::vec2> &texCoords,
                         const std::vector<glm::vec3> &normals) {

    Vertex vertex = {};
    std::stringstream ss(token);
    std::string item;
    int part = 0;
    while (std::getline(ss, item, '/')) {
      if (!item.empty()) {
        // convert the string to int
        int index = std::stoi(item);
        if (part == 0) {
          // wether start of the token. as it always 1 and i need the second
          // part
          int vIdx = (index > 0) ? index - 1
                                 : static_cast<int>(positions.size()) + index;
          vertex.position = positions[vIdx];
        } else if (part == 1) {
          int vtIdx = (index > 0) ? index - 1
                                  : static_cast<int>(texCoords.size()) + index;
          vertex.texCoord = texCoords[vtIdx];
        } else if (part == 2) {
          int vnIdx = (index > 0) ? index - 1
                                  : static_cast<int>(normals.size()) + index;
          vertex.normal = normals[vnIdx];
        }
      }
      part++;
    }
    return vertex;
  }

public:
  bool loadObjModel(const std::string &filePath,
                    std::vector<Vertex> &outVertices) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
      std::cerr << "failed to open the obj file with filepath: " << filePath
                << std::endl;
      throw std::runtime_error("failed to open the obj file");
      return false;
    }

    std::vector<glm::vec3> tempPositions;
    std::vector<glm::vec2> tempTexCoords;
    std::vector<glm::vec3> tempNormals;
    std::string line;
    while (std::getline(file, line)) {
      if (line.empty() || line[0] == '#') {
        continue;
      }

      // get the prefix wether is vt or v or f etc..
      std::stringstream ss(line);
      std::string prefix;
      ss >> prefix;
      if (prefix == "v") {
        glm::vec3 pos;
        ss >> pos.x >> pos.y >> pos.z;
        tempPositions.push_back(pos);
      } else if (prefix == "vt") {
        glm::vec2 uv;
        ss >> uv.x >> uv.y;
        tempTexCoords.push_back(uv);
      } else if (prefix == "vn") {
        glm::vec3 normals;
        ss >> normals.x >> normals.y >> normals.z;
        tempNormals.push_back(normals);
      } else if (prefix == "f") {
        std::vector<Vertex> faceVertices;
        std::string vertexToken;
        while (ss >> vertexToken) {
          faceVertices.push_back(parseFaceVertex(vertexToken, tempPositions,
                                                 tempTexCoords, tempNormals));
        }
        // Triangle fan triangulation (handles triangles, quads, and n-gons)
        for (size_t i = 1; i + 1 < faceVertices.size(); ++i) {
          outVertices.push_back(faceVertices[0]);
          outVertices.push_back(faceVertices[i]);
          outVertices.push_back(faceVertices[i + 1]);
        }
      }
    }
    return true;
  }
};
