#include "FurHamster.h"
namespace AppState {
int hairsPerPart=8000;
float furLength=0.045f;
int furColorMode=0;
float cameraYaw=-90.0f, cameraPitch=10.0f, cameraDistance=4.8f;
float lastMouseX=0.0f, lastMouseY=0.0f;
bool firstMouse=true, mousePressed=false;
unsigned int shaderProgram=0;
Mesh hamsterSphere;
FurMesh hamsterFur;
}
