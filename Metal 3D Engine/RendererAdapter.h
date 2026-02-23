//
//  RendererAdapter.h
//  Metal 3D Engine
//
//  Created by Ray Hsiao Muguang on 2026/2/21.
//

#import "QuartzCore/CAMetalLayer.h"
#import "Metal/MTLDevice.h"
#import "Renderer.hpp"

@interface RendererAdapter : NSObject {
    Renderer* _pRenderer;
}
-(void)draw:(id <CAMetalDrawable>) drawable device: (id <MTLDevice>) device;
@end
