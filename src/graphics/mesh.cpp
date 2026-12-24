#include "mesh.h"
#include <tiny_obj_loader.h>
#include <cstdio>
#include <string>

using namespace std;

static const int FLOATS_PER_VERTEX = 8; // pozicija 3, UV 2, normala 3

void Mesh::create_cube() {
    // 4 temena po strani, jer svaka strana ima svoju normalu i UV
    vector<float> vertices = {
        // x, y, z            u, v         normala
        // napred
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,  0.0f,  0.0f,  1.0f,
        // nazad
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  0.0f, -1.0f,
        // levo
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, -1.0f,  0.0f,  0.0f,
        // desno
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f,  1.0f,  0.0f,  0.0f,
        // gore
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  1.0f,  0.0f,
        // dole
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 1.0f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 1.0f,  0.0f, -1.0f,  0.0f
    };

    // Svaka strana su 2 trougla, suprotno od kazaljke na satu
    vector<unsigned int> indices = {
         0,  1,  2,   0,  2,  3,
         4,  5,  6,   4,  6,  7,
         8,  9, 10,   8, 10, 11,
        12, 13, 14,  12, 14, 15,
        16, 17, 18,  16, 18, 19,
        20, 21, 22,  20, 22, 23
    };

    upload(vertices, indices);
}

void Mesh::load_obj(const char* filename) {
    string path = string(ASSET_DIR) + "/models/" + filename;

    tinyobj::attrib_t attrib;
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

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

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
    shader.set_vec3("uColor", glm::vec3(1.0f));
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