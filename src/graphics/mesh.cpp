#include "mesh.h"
#include <tiny_obj_loader.h>
#include <cstdio>
#include <string>

using namespace std;

static const int FLOATS_PER_VERTEX = 8; // position 3, UV 2, normal 3

void Mesh::create_cube() {
    // Every face has its own 4 corners, because UV and normal are different on each face
    vector<float> vertices = {
        // x, y, z            u, v         normal
        // front
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,  0.0f,  0.0f,  1.0f,
        // back
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  0.0f, -1.0f,
        // left
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, -1.0f,  0.0f,  0.0f,
        // right
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f,  1.0f,  0.0f,  0.0f,
        // top
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  1.0f,  0.0f,
        // bottom
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 1.0f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 1.0f,  0.0f, -1.0f,  0.0f
    };

    // Two triangles per face, counter-clockwise when looking at the face from outside
    vector<unsigned int> indices = {
         0,  1,  2,   0,  2,  3,  // front
         4,  5,  6,   4,  6,  7,  // back
         8,  9, 10,   8, 10, 11,  // left
        12, 13, 14,  12, 14, 15,  // right
        16, 17, 18,  16, 18, 19,  // top
        20, 21, 22,  20, 22, 23   // bottom
    };

    upload(vertices, indices);
}

void Mesh::load_obj(const char* filename) {
    string path = string(ASSET_DIR) + "/models/" + filename;

    tinyobj::attrib_t attrib; // all positions, UVs and normals from the file
    vector<tinyobj::shape_t> shapes;
    vector<tinyobj::material_t> materials;
    string warning, error;
    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warning, &error, path.c_str())) {
        printf("Can't open model: %s\n%s\n", path.c_str(), error.c_str());
        return;
    }

    vector<float> vertices;
    vector<unsigned int> indices;

    for (const tinyobj::shape_t& shape : shapes) {
        for (const tinyobj::index_t& index : shape.mesh.indices) {
            int p = 3 * index.vertex_index;
            int t = 2 * index.texcoord_index;
            int n = 3 * index.normal_index;

            indices.push_back(vertices.size() / FLOATS_PER_VERTEX);

            vertices.push_back(attrib.vertices[p]);
            vertices.push_back(attrib.vertices[p + 1]);
            vertices.push_back(attrib.vertices[p + 2]);
            vertices.push_back(attrib.texcoords[t]);
            vertices.push_back(attrib.texcoords[t + 1]);
            vertices.push_back(attrib.normals[n]);
            vertices.push_back(attrib.normals[n + 1]);
            vertices.push_back(attrib.normals[n + 2]);
        }
    }

    upload(vertices, indices);
}

void Mesh::upload(const vector<float>& vertices, const vector<unsigned int>& indices) {
    index_count = indices.size();

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    int stride = FLOATS_PER_VERTEX * sizeof(float);

    // Position: first 3 floats of every vertex
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // UV: 2 floats after the position
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Normal: 3 floats after the UV
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);
}

void Mesh::draw(const Shader& shader, const glm::mat4& model, const glm::vec3& color) const {
    shader.set_mat4("uModel", model);
    shader.set_vec3("uColor", color);
    shader.set_int("uTextured", 0);

    draw_triangles();
}

void Mesh::draw(const Shader& shader, const glm::mat4& model, const Texture& texture, const glm::vec2& uv_scale) const {
    shader.set_mat4("uModel", model);
    shader.set_vec3("uColor", glm::vec3(1.0f)); // white keeps the image colors
    shader.set_vec2("uUVScale", uv_scale);
    shader.set_int("uTextured", 1);
    texture.bind();

    draw_triangles();
}

void Mesh::draw_triangles() const {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, (void*)0);
}

void Mesh::destroy() {
    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
}