#ifndef _ACAMERA_H
#define _ACAMERA_H



#ifdef _WIN32
	#include <windows.h>    // included in all Windows apps
	#include <winuser.h>    // Windows constants
	#include <GL/gl.h>
	#include <GL/glu.h>
#else
	#include <OpenGL/gl.h>
	#include <OpenGL/glu.h>
#endif

#include <iostream>

#include <math.h>

#include "../Math/Constants.h"
#include "../Math/CVector3.h"

#define CAM_PI  3.1415926535897
//#define DEG2RAD(a)	(CAM_PI/180*(a)) 
//#define RAD2DEG(a)	(180/CAM_PI*(a))


// This was created to allow you to use this camera code in your projects
// without having to cut and paste code.  This file and camera.cpp should be
// added to your project.

// This is our camera class
class ACamera {

public:

	CVector3 m_vPosition;								// The camera's position
	CVector3 m_vView;									// The camera's View
	CVector3 m_vUpVector;								// The camera's UpVector

	// Do I need all this or should I start from scratch ??
	enum CAMERA_STATE { ROTATING, FREE_MOVE, PATH_CONTROLLED };
	CAMERA_STATE STATE;

	float circleXRot;
	float circleYRot;

	float circleXPadding;
	float circleXRotMin;
	float circleXRotMax;
	float circleXRotMinPadded;
	float circleXRotMaxPadded;

	float rotSpeedX;
	float rotSpeedY;

	float circleRadius;
	float maxCircleRadius;
	float minCircleRadius;

	float maxCircleRadiusPadded;
	float minCircleRadiusPadded;

	float slowDownPadding; 

	float forwardSpeed;

	float oldMouseX, oldMouseY;

	float pi, pi2;


	// some temp variables
	float tmpa, tmpb;			// for radians angle computation
	float cx,sx,cy,sy,cz,sz;	// for position from angle computation


	// Our camera constructor
	ACamera();	

	ACamera( float posx, float posy, float posz,
			 float viewx, float viewy, float viewz,
			 float upx, float upy, float upz);	


	void commonInit( void );

	// set the rotation and radius when the camera is moved in non-LOCKEd state
	void setRotationAndRadiusFromPosition( void );

	// set the position from the shere variables 
	void setPositionFromSphereValues( void );

	// accepts normalized mouse axis (0.0 to 1.0) and button input
	void acceptMouseMove( float x, float y, bool LMButtonDown, bool RMButtonDown );
	void acceptMouseDown( float x, float y, bool LMButtonDown, bool RMButtonDown );

	// newState == ROTATING; newState == FREE_MOVE; newState == PATH_CONTROLLED;
	void changeState( int newState ); 
	void cycleState();

	// called to run the camera simulation
	void update( void );

	// called to add speed to whatever smulation state we're in
	void impulseForward( float speed );
	void impulseSideways( float speed );

	// sets the view matrix to the cameras
	void setCameraTransformOnWorld( void ); 


	// This changes the position, view, and up vector of the camera.
	// This is primarily used for initialization
	void PositionCamera(float positionX, float positionY, float positionZ,
			 		    float viewX,     float viewY,     float viewZ,
						float upVectorX, float upVectorY, float upVectorZ);



	// should I make all the rest private ?? ////////


	// This rotates the camera's view around the position depending on the values passed in.
	void RotateView(float X, float Y, float Z);

	// This moves the camera's view by the mouse movements (First person view)
	void MoveCameraByMouse(int mouseX, int mouseY);

	// This rotates the camera around a point (I.E. your character).
	// vCenter is the point that we want to rotate the position around.
	// Like the other rotate function, the X, Y and Z are the axis to rotate around.
	void RotateAroundPoint(CVector3 vCenter, float X, float Y, float Z);

	// This strafes the camera left or right depending on the speed (+/-) 	
	void StrafeCamera(float speed);

	// This will move the camera forward or backward depending on the speed
	void MoveCamera(float speed);

};


#endif
