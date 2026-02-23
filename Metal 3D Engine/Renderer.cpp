//
//  Renderer.cpp
//  Metal 3D Engine
//
//  Created by Ray Hsiao Muguang on 2026/2/21.
//

#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION

#include "Renderer.hpp"
#include <vector>

Renderer::Renderer(CA::MetalDrawable* const pDrawable, MTL::Device* const pDevice):
    _pDrawable(pDrawable),
    _pDevice(pDevice),
    _pCommandQueue(_pDevice->newCommandQueue()),
    _pRenderPipelineState(nullptr, [](MTL::RenderPipelineState* const p) { p->release(); })
    { buildShaders(); }

Renderer::~Renderer() {
    _pCommandQueue->release();
}

void Renderer::buildShaders() {
    const std::unique_ptr<MTL::Library, void(*)(MTL::Library* const)> pLib(_pDevice->newDefaultLibrary(), [](MTL::Library* const l) {l->release(); });
    const std::unique_ptr<MTL::Function, void(*)(MTL::Function* const)> pVertexFn(pLib.get()->newFunction(NS::String::string("vertexShader", NS::UTF8StringEncoding)), [](MTL::Function* const f) { f->release(); });
    const std::unique_ptr<MTL::Function, void(*)(MTL::Function* const)>pFragmentFn(pLib.get()->newFunction(NS::String::string("fragmentShader", NS::UTF8StringEncoding)), [](MTL::Function* const f) { f->release(); });
    
    const std::unique_ptr<MTL::RenderPipelineDescriptor, void(*)(MTL::RenderPipelineDescriptor* const)> pRpd(MTL::RenderPipelineDescriptor::alloc()->init(), [](MTL::RenderPipelineDescriptor* const d) { d-> release(); });
    pRpd.get()->setVertexFunction(pVertexFn.get());
    pRpd.get()->setFragmentFunction(pFragmentFn.get());
    pRpd.get()->colorAttachments()->object(0)->setPixelFormat(MTL::PixelFormatBGRA8Unorm);
    
    NS::Error* pErr {nullptr};
    _pRenderPipelineState.reset(_pDevice->newRenderPipelineState(pRpd.get(), &pErr));
    if (!_pRenderPipelineState.get()) {
        __builtin_printf("%s", pErr->localizedDescription()->utf8String());
    }
}

void Renderer::draw() const {
    // Create buffer for CPU to store commands in
    MTL::CommandBuffer* pCmdBuf = _pCommandQueue->commandBuffer();
    MTL::RenderPassDescriptor* pRpd = MTL::RenderPassDescriptor::alloc()->init();
    // Set attributes of objects
    pRpd->colorAttachments()->object(0)->setTexture(_pDrawable->texture());
    pRpd->colorAttachments()->object(0)->setLoadAction(MTL::LoadActionClear);
    pRpd->colorAttachments()->object(0)->setClearColor(MTL::ClearColor::Make(0.0, 1.0, 0.0, 1.0));
    
    const std::vector<float> triangle = {
        0.0f, 0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f
    };
        
    const std::unique_ptr<MTL::Buffer, void(*)(MTL::Buffer* const)> pVertexBuffer(_pDevice->newBuffer(triangle.data(), sizeof(float) * 9, MTL::ResourceStorageModeShared), [](MTL::Buffer* const b) { b->release(); });
    
    MTL::RenderCommandEncoder* pEnc = pCmdBuf->renderCommandEncoder(pRpd);
    pEnc->setRenderPipelineState(_pRenderPipelineState.get());
    pEnc->setVertexBuffer(pVertexBuffer.get(), 0, 5);
    pEnc->drawPrimitives(MTL::PrimitiveTypeTriangle, NS::UInteger(0), NS::UInteger(3));
    // Stop sending commands to buffer
    pEnc->endEncoding();
    // Schedule the drawing of the object
    pCmdBuf->presentDrawable(_pDrawable);
    // Send data over to GPU
    pCmdBuf->commit();
    
    // Tell CPU to deallocate memory
    pRpd->release();
}
