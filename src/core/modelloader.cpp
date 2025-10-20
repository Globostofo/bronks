#include "bronks/core/modelloader.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/resource/materials/material.h"
#include "bronks/resource/materials/texture2dmaterial.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/texture.h"

BronksGL::Texture *processTexture(const aiMaterial *material, aiTextureType type, const std::string &directory)
{
    if (material->GetTextureCount(type))
    {
        aiString str;
        material->GetTexture(type, 0, &str);
        return &BronksGL::Texture::loadFromFile(directory + str.C_Str());
    }
    return nullptr;
}

BronksGL::Object *processNode(BronksGL::Scene &bScene, std::vector<BronksGL::Material *> &bMaterials, std::vector<BronksGL::Mesh *> &bMeshes, std::vector<unsigned> &meshMat, const aiScene *scene, const aiNode *node)
{
    BronksGL::Object *obj = new BronksGL::Object(bScene);
    for (int i=0; i<node->mNumMeshes; ++i)
        obj->addComponent(*new BronksGL::MeshRenderer(bMeshes[node->mMeshes[i]], bMaterials[meshMat[node->mMeshes[i]]]));

    for (int i=0; i<node->mNumChildren; ++i)
        obj->getNode().addChild(&processNode(bScene, bMaterials, bMeshes, meshMat, scene, node->mChildren[i])->getNode());
    
    return obj;
}

BronksGL::Object &BronksGL::ModelLoader::loadModel(Scene &bScene, Program &program, const std::string &model_directory, const std::string &model_file)
{
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(model_directory + model_file, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals | aiProcess_JoinIdenticalVertices);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)
        throw new std::runtime_error("Error while loading model \"" + model_directory + model_file + "\": " + importer.GetErrorString());

    std::vector<Material *> bMaterials(scene->mNumMaterials);
    for (int i=0; i<scene->mNumMaterials; ++i)
    {
        const aiMaterial *material = scene->mMaterials[i];
        Texture2dMaterial *tex_mat_data = new Texture2dMaterial();
        tex_mat_data->setTexture(processTexture(material, aiTextureType_DIFFUSE, model_directory));
        tex_mat_data->setSpecularTexture(processTexture(material, aiTextureType_SPECULAR, model_directory));
        bMaterials[i] = new Material(&program, tex_mat_data);
    }

    std::vector<Mesh *> bMeshes(scene->mNumMeshes);
    std::vector<unsigned> meshMat(scene->mNumMeshes);
    for (int i=0; i<scene->mNumMeshes; ++i)
    {
        const aiMesh *mesh = scene->mMeshes[i];

        std::vector<float> vertices(8*mesh->mNumVertices);
        for (int j=0; j<mesh->mNumVertices; ++j)
        {
            vertices[8*j+0] = mesh->mVertices[j].x;
            vertices[8*j+1] = mesh->mVertices[j].y;
            vertices[8*j+2] = mesh->mVertices[j].z;
            vertices[8*j+3] = mesh->mNormals[j].x;
            vertices[8*j+4] = mesh->mNormals[j].y;
            vertices[8*j+5] = mesh->mNormals[j].z;
            if (mesh->mTextureCoords[0])
            {
                vertices[8*j+6] = mesh->mTextureCoords[0][j].x;
                vertices[8*j+7] = mesh->mTextureCoords[0][j].y;
            }
            else
            {
                vertices[8*j+6] = 0.0f;
                vertices[8*j+7] = 0.0f;
            }
        }

        std::vector<unsigned> indices(3*mesh->mNumFaces);
        for (int j=0; j<mesh->mNumFaces; ++j)
            for (int k=0; k<mesh->mFaces[j].mNumIndices; ++k)
                indices[3*j+k] = mesh->mFaces[j].mIndices[k];

        bMeshes[i] = new Mesh(vertices, indices);
        meshMat[i] = mesh->mMaterialIndex;
    }

    return *processNode(bScene, bMaterials, bMeshes, meshMat, scene, scene->mRootNode);
}
