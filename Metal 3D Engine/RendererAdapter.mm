//
//  RendererAdapter.m
//  Metal 3D Engine
//
//  Created by Ray Hsiao Muguang on 2026/2/21.
//

#import "RendererAdapter.h"

@implementation RendererAdapter
-(void)draw:(id <CAMetalDrawable>) drawable device: (id <MTLDevice>) device {
    _pRenderer = new Renderer((__bridge CA::MetalDrawable *)drawable, (__bridge MTL::Device *)device);
    _pRenderer->draw();
}

-(void)dealloc {
    delete _pRenderer;
}
@end
