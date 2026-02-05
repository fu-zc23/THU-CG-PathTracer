// 独立实现（在 PA1 框架上修改）
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <omp.h>

#include "scene_parser.hpp"
#include "image.hpp"
#include "camera.hpp"
#include "group.hpp"
#include "light.hpp"
#include "ray_tracer.hpp"
#include "path_tracer.hpp"
#include "rng.hpp"

#include <string>

using namespace std;

int main(int argc, char *argv[]) {
    for (int argNum = 1; argNum < argc; ++argNum) {
        std::cout << "Argument " << argNum << " is: " << argv[argNum] << std::endl;
    }

    if (argc != 3) {
        cout << "Usage: ./bin/PA1 <input scene file> <output bmp file>" << endl;
        return 1;
    }
    string inputFile = argv[1];
    string outputFile = argv[2];  // only bmp is allowed.

    SceneParser sceneParser(inputFile.c_str());
    Camera *camera = sceneParser.getCamera();
    int width = camera->getWidth();
    int height = camera->getHeight();
    Image image(width, height);

    // 光线追踪
    // for (int x = 0; x < width; ++x) {
    //     for (int y = 0; y < height; ++y) {
    //         Ray camRay = camera->generateRay(Vector2f(x, y));
    //         Vector3f color = traceRay(camRay, sceneParser, 5, 1.0f);
    //         image.SetPixel(x, y, color);
    //     }
    // }

    // 路径追踪
    const int spp = 1000;  // samples per pixel
    #pragma omp parallel for schedule(dynamic, 1)
    for (int x = 0; x < width; ++x) {
        if (omp_get_thread_num() == 0) {
            fprintf(stderr, "\rRendering (%d spp) %5.2f%%", spp, 100.0f * x / (width - 1));
        }
        for (int y = 0; y < height; ++y) {
            Vector3f pixelColor = Vector3f::ZERO;

            for (int s = 0; s < spp; ++s) {
                Ray camRay = camera->generateRay(Vector2f(x, y));
                pixelColor += pathTrace(camRay, sceneParser, 0);
            }

            pixelColor *= 1.0 / spp;
            image.SetPixel(x, y, pixelColor);
        }
    }

    fprintf(stderr, "\nRendering done.\n");
    image.SaveImage(outputFile.c_str());
    return 0;
}

