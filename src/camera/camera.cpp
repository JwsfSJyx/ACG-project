#include "camera.h"
Camera::Camera(int width,int height) {
    position={1.8,1.65,-1.0}; Vec3 target{-0.6,1.55,11};
    forward=normalize(target-position); right=normalize(cross({0,1,0},forward)); up=cross(forward,right);
    scale=std::tan(58*pi/360); aspect=static_cast<double>(width)/height;
}
Ray Camera::generateRay(double pixelX,double pixelY,int width,int height) const {
    double horizontal=(2*pixelX/width-1)*aspect*scale;
    double vertical=(1-2*pixelY/height)*scale;
    return {position,normalize(forward+right*horizontal+up*vertical)};
}

