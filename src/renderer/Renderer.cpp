#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>
#include "renderer/Renderer.h"
#include "renderer/Shader.h"
#include "Player.h"
#include <iostream>
#include <memory>

Renderer::Renderer()
    : projectionLocation(-1),
      viewLocation(-1),
      modelLocation(-1),
      capsuleShader("capsule")
{
}

Renderer::~Renderer()
{
}

bool Renderer::initialize(const AnimationFrame& idleFrame, 
    const Skeleton& skeleton,
    Player& player
)
{
    capsuleShader.use();
    //   glm::vec3 center(0.0f, 0.0f, 115.0f);

    //   glm::vec3 cameraPos(0.0f, 0.0f, 900.0f);
    //   glm::vec3 target(0.0f, 0.0f, 0.0f);
    //   glm::vec3 up(0.0f, 1.0f, 0.0f);

    // glm::mat4 view = glm::lookAt(cameraPos, target, up);

    // float aspect = 1280.0f / 720.0f;
    // float halfWidth = 450.0f;
    // float halfHeight = halfWidth / aspect;   // 253.125

    // glm::mat4 projection = glm::ortho(
    //     -halfWidth, halfWidth,
    //     -halfHeight, halfHeight,
    //      0.1f, 2000.0f
    // );


   glm::vec3 cameraPos(0.0f, -900.0f, 115.0f);
   glm::vec3 target(0.0f,    0.0f, 115.0f);
   glm::vec3 up(0.0f, 0.0f, 1.0f);

   glm::mat4 view = glm::lookAt(cameraPos, target, up);

    float aspect = 1280.0f / 720.0f;
    float halfWidth = 450.0f;
    float halfHeight = halfWidth / aspect;   // 253.125

    glm::mat4 projection = glm::ortho(
        -halfWidth, halfWidth,
        65.0f - halfHeight, 65.0f + halfHeight,   // -138.125 .. 368.125
         0.1f, 2000.0f
    );
 glm::mat4 model = glm::mat4(1.0f);

    capsuleShader.setMat4("uView", view);
    capsuleShader.setMat4("uProjection", projection);
    capsuleShader.setMat4("uModel", model);
    initialRender(idleFrame, skeleton, player);
    return true;
}
void Renderer::initialRender(
    const AnimationFrame& idleFrame,
    const Skeleton& skeleton,
    Player& player
){
    int XdirectionMultiplier = (player.towardsRight?1:-1);
    int YdirectionMultiplier = (player.facingScreen?1:-1);
    float YdirectionOffset = player.facingScreen?0.0f:-30.0f;
    capsuleShader.use();
    for(Capsule& capsule: player.capsules){
        std::string edgeName = capsule.edgeName;
        if(player.towardsRight != player.facingScreen){
            if(edgeName.ends_with("_1")) edgeName.replace(edgeName.size() - 1, 1, "2");
            else if(edgeName.ends_with("_2")) edgeName.replace(edgeName.size() - 1, 1, "1");
        }
        auto it = skeleton.bones.find(capsule.edgeName);
        
        if(it == skeleton.bones.end()) continue;
        // std::cout << "Fetch node position" << std::endl;
        const NodePosition& node1 = idleFrame.nodes[it->second[0]];
        const NodePosition& node2 = idleFrame.nodes[it->second[1]];
        // std::cout << "node position fetched!" << std::endl;

        glm::vec3 p1((node1.x - player.playerPosition.absPosition) * XdirectionMultiplier + player.playerPosition.absPosition, node1.y * YdirectionMultiplier + YdirectionOffset, node1.z);
        glm::vec3 p2((node2.x - player.playerPosition.absPosition) * XdirectionMultiplier + player.playerPosition.absPosition, node2.y * YdirectionMultiplier + YdirectionOffset, node2.z);
        capsule.createMesh(p1, p2, 128 , 64);
        // std::cout << "Mesh created!" << std::endl;
        capsule.initializeBuffers();
    }
}

void Renderer::renderFrame(
    const AnimationFrame& frame,
    const Skeleton& skeleton,
    const AnimationFrame& idleFrame,
    Player& player
)
{
    int XdirectionMultiplier = (player.towardsRight?1:-1);
    int YdirectionMultiplier = (player.facingScreen?1:-1);
    float YdirectionOffset = player.facingScreen?0.0f:-30.0f;
    // std::cout << "X multiplier " << XdirectionMultiplier << std::endl; 
    if(frame.nodes.size() < 18) return;
    float offsetX = frame.nodes[18].x;
    glm::vec3 offset = glm::vec3(offsetX * (1 - player.alphaM), 0.0f, 0.0f);
    capsuleShader.use();
    for (Capsule& capsule : player.capsules)
    {
        std::string edgeName = capsule.edgeName;
        if(player.facingScreen != player.towardsRight){
            if(edgeName.ends_with("_1")) edgeName.replace(edgeName.size() - 1, 1, "2");
            else if(edgeName.ends_with("_2")) edgeName.replace(edgeName.size() - 1, 1, "1");
        }
        auto it = skeleton.bones.find(edgeName);
        if (it == skeleton.bones.end()){
            continue;
        }

        const NodePosition& node1 =
            frame.nodes[it->second[0]];
        const NodePosition& deltaNode1 =
            idleFrame.nodes[it->second[0]];

        const NodePosition& node2 =
            frame.nodes[it->second[1]];
        const NodePosition& deltaNode2 =
            idleFrame.nodes[it->second[1]];
            
        glm::vec3 p1((node1.x + deltaNode1.x - (player.playerPosition.rootOffset + player.currentRelFrame.nodes[18].x)) * XdirectionMultiplier + (player.playerPosition.absPosition), (node1.y + deltaNode1.y) * YdirectionMultiplier + YdirectionOffset, node1.z + deltaNode1.z);
        glm::vec3 p2((node2.x + deltaNode2.x - (player.playerPosition.rootOffset + player.currentRelFrame.nodes[18].x)) * XdirectionMultiplier + (player.playerPosition.absPosition), (node2.y + deltaNode2.y) * YdirectionMultiplier + YdirectionOffset, node2.z + deltaNode2.z);
        p1 = p1 - offset;
        p2 = p2 - offset;
        
        

        capsule.transformMesh(p1, p2);
        capsuleShader.setMat4("uModel", capsule.transform);

        glBindVertexArray(capsule.mesh.VAO);
        glDrawElements(
            GL_TRIANGLES,
            static_cast<GLsizei>(capsule.mesh.indices.size()),
            GL_UNSIGNED_INT,
            nullptr
        );
    }

    glBindVertexArray(0);
}



