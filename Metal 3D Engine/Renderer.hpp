//
//  Renderer.hpp
//  Metal 3D Engine
//
//  Created by Ray Hsiao Muguang on 2026/2/21.
//

#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>

class Renderer {
public:
    Renderer(CA::MetalDrawable* const pDrawable, MTL::Device* const pDevice);
    ~Renderer();
    void draw() const;
    
private:
    CA::MetalDrawable* _pDrawable;
    MTL::Device* const _pDevice;
    MTL::CommandQueue* const _pCommandQueue;
    std::unique_ptr<MTL::RenderPipelineState, void(*)(MTL::RenderPipelineState*)> _pRenderPipelineState;
    void buildShaders();
};
