
#include "ACamera.h"


///////////////////////////////// ACamera \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This is the class constructor
/////
///////////////////////////////// ACamera \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

ACamera::ACamera()
{
	CVector3 vZero = {0.0, 0.0, 0.0};		// Init a vVector to 0 0 0 for our position
	CVector3 vView = {0.0, 1.0, 0.5};		// Init a starting view vVector (looking up and out the screen) 
	CVector3 vUp   = {0.0, 0.0, 1.0};		// Init a standard up vVector (Rarely ever changes)

	m_vPosition	= vZero;					// Init the position to zero
	m_vView		= vView;					// Init the view to a std starting view
	m_vUpVector	= vUp;						// Init the UpVector

	commonInit();
}

ACamera::ACamera( float posx, float posy, float posz,
				  float viewx, float viewy, float viewz,
				  float upx, float upy, float upz) 
{

	m_vPosition.x = posx;
	m_vPosition.y = posy;
	m_vPosition.z = posz;
	
	m_vView.x = viewx;
	m_vView.y = viewy;
	m_vView.z = viewz;

	m_vUpVector.x = upx;
	m_vUpVector.y = upy;
	m_vUpVector.z = upz;

	commonInit();
}

void ACamera::commonInit() 
{

	pi  = (float) CAM_PI;
	pi2 = (float) (CAM_PI * 2.0);


	STATE = ROTATING;

	slowDownPadding = 2.0f;

	circleXRot = 0.0f;
	circleYRot = 0.0f;

	rotSpeedX = 0.0f;
	rotSpeedY = 0.0f;

	circleXPadding = 3.0f;
	circleXRotMin = 3.0;
	circleXRotMax = 90.0f;
	circleXRotMinPadded = circleXRotMin + circleXPadding;
	circleXRotMaxPadded = circleXRotMax - circleXPadding;

	circleRadius = 0.0f;

	maxCircleRadius = 1200.0f;
	minCircleRadius = 2.0f;

	maxCircleRadiusPadded = maxCircleRadius - slowDownPadding;
	minCircleRadiusPadded = minCircleRadius + slowDownPadding;

	forwardSpeed = 0.0f;

	oldMouseX = 0.0f; 
	oldMouseY = 0.0f;

}

void ACamera::acceptMouseDown( float x, float y, bool LMButtonDown, bool RMButtonDown ) 
{
	oldMouseX = x;
	oldMouseY = y;
}

void ACamera::impulseForward( float speed ) 
{


	switch ( STATE ) 
	{
	
		case ROTATING:

			if ( circleRadius < minCircleRadiusPadded) 
			{ 
				if (speed > 0.0f ) 
				{ 
					forwardSpeed += speed;			
				}
			} 
			else if ( circleRadius > maxCircleRadiusPadded) 
			{ 
				if (speed < 0.0f ) 
				{ 
					forwardSpeed += speed;
				}
			} 
			else 
			{
				forwardSpeed += speed;		
			}
			
			break;

		case FREE_MOVE:
			break;

		case PATH_CONTROLLED:
			break;

		default: 
			break;
	}

}

void ACamera::changeState( int newState ) 
{

	if ( newState == 0) 
	{
		STATE = ROTATING;
		forwardSpeed = 0.0;
		rotSpeedX = 0.0f;
		rotSpeedY = 0.0f;
		setRotationAndRadiusFromPosition();
	} 
	else if ( newState == 1 )
	{
		STATE = FREE_MOVE;	
	} 
	else if ( newState == 2 )
	{
		STATE = PATH_CONTROLLED;	
	}
	
}

// accepts normalized mouse axis (0.0 to 1.0) and button input
void ACamera::acceptMouseMove( float x, float y, bool LMButtonDown, bool RMButtonDown ) 
{

	switch ( STATE ) 
	{
	
		case ROTATING:
			if (RMButtonDown) 
			{
				// notice they are flipped
				//rotSpeed = ( ((x-oldMouseX)* 0.1f) + rotSpeed) * 0.5f; //rotSpeed = ((x-oldMouseX)+rotSpeed)*0.5f;
				rotSpeedX += (y-oldMouseY)*1.5f;
				rotSpeedY += (x-oldMouseX)*1.5f;
			}
			
			break;

		case FREE_MOVE:
			break;

		case PATH_CONTROLLED:
			break;

		default: 
			break;
	}

	oldMouseX = x;
	oldMouseY = y;
}

void ACamera::update() 
{

	//float tmpcircleXRot, tmpcircleYRot;

	switch ( STATE ) 
	{
	
		case ROTATING:

			circleXRot += rotSpeedX;
			rotSpeedX *= 0.988f;

			circleYRot += rotSpeedY;
			rotSpeedY *= 0.988f;

			if ( circleXRot < circleXRotMinPadded) 
			{  
				if (rotSpeedX < 0.0f ) 
				{ 
					rotSpeedX *= ((circleXRot-circleXRotMinPadded)/circleXPadding)+1.0f;
				}
			} 
			else if ( circleXRot > circleXRotMaxPadded) 
			{ 
				if (rotSpeedX > 0.0f ) 
				{
					rotSpeedX *= 1.0f-((circleXRot-circleXRotMaxPadded)/circleXPadding);
				}
			}


			if ( circleRadius < minCircleRadiusPadded) 
			{ // if it's within the min slowdown zone
				if (forwardSpeed < 0.0f ) 
				{
					// and speed is negative, meaning we'll continue downwards
					forwardSpeed *= ((circleRadius-minCircleRadiusPadded)/slowDownPadding)+1.0f;
				}
			} 
			else if ( circleRadius > maxCircleRadiusPadded) 
			{ // if it's within the max slowdown zone
				if (forwardSpeed > 0.0f ) 
				{ // and speed is positive, meaning we'll continue upwards
					forwardSpeed *= 1.0f-((circleRadius-maxCircleRadiusPadded)/slowDownPadding);
					//printf("%f \n", 1.0f-((circleRadius-maxCircleRadiusPadded)/slowDownPadding));
				}
			}

			circleRadius += forwardSpeed;
			forwardSpeed *= 0.98f;
		
			if ( circleRadius > maxCircleRadius) { circleRadius = maxCircleRadius; } 
			if ( circleRadius < minCircleRadius) { circleRadius = minCircleRadius; } 

			if (circleXRot > 360.0f) {    circleXRot -= 360.0f; } 
			else if (circleXRot < 0.0f) { circleXRot += 360.0f; }
			
			if (circleYRot > 360.0f) {    circleYRot -= 360.0f; } 
			else if (circleYRot < 0.0f) { circleYRot += 360.0f; }

			//printf( "camera, angles: %f,%f  radius: %f\n", circleXRot, circleYRot, circleRadius);

			setPositionFromSphereValues();

			break;
		case FREE_MOVE:

			break;
		case PATH_CONTROLLED:

			break;
		default: 
			break;
	}

}

void ACamera::setCameraTransformOnWorld( void ) 
{

	// perhaps exchange this for the other alternaive lookat later
	gluLookAt(m_vPosition.x, m_vPosition.y, m_vPosition.z,	
			  m_vView.x,	 m_vView.y,     m_vView.z,	
			  m_vUpVector.x, m_vUpVector.y, m_vUpVector.z);

}

void ACamera::setPositionFromSphereValues( void ) 
{


	m_vPosition.y = (circleRadius) * sin(circleXRot * CAM_PI / 180.0); 
	double temp = (circleRadius) * cos(circleXRot * CAM_PI / 180.0); 
	m_vPosition.x = temp * cos(circleYRot * CAM_PI / 180.0); 
	m_vPosition.z = temp * sin(circleYRot * CAM_PI / 180.0); 
	
	//printf(" %f, %f, %f \n", m_vPosition.x, m_vPosition.y, m_vPosition.z );

}


// set the rotation and radius when the camera is moved in non-LOCKEd state
void ACamera::setRotationAndRadiusFromPosition( void ) 
{

	// compute y rotation
	tmpa = m_vPosition.x - m_vView.x;
	tmpb = m_vPosition.z - m_vView.z;

	circleYRot = RAD2DEG( atan2f( tmpb , tmpa ) ); // is this right ? it's tmpb,tmpa in Flash
	//circleXRot = fmodf( circleXRot , 360.0f );

	// compute x rotation
	tmpa = m_vPosition.z - m_vView.z;
	tmpb = m_vPosition.y - m_vView.y;

	circleXRot = RAD2DEG( atan2f( tmpb , tmpa ) ); 
	//circleYRot = fmodf( circleYRot , 360.0f );


	// compute radius (distance)
	float tmpx, tmpy, tmpz;

	tmpx = m_vView.x - m_vPosition.x;
	tmpy = m_vView.y - m_vPosition.y;
	tmpz = m_vView.z - m_vPosition.z;

	// compute radius 
	circleRadius = sqrtf( tmpx*tmpx + tmpy*tmpy + tmpz*tmpz );
}




///////////////////////////////// POSITION CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function sets the camera's position and view and up vVector.
/////
///////////////////////////////// POSITION CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void ACamera::PositionCamera(float positionX, float positionY, float positionZ,
				  		     float viewX,     float viewY,     float viewZ,
							 float upVectorX, float upVectorY, float upVectorZ)
{
	CVector3 vPosition	= {positionX, positionY, positionZ};
	CVector3 vView		= {viewX, viewY, viewZ};
	CVector3 vUpVector	= {upVectorX, upVectorY, upVectorZ};

	// The code above just makes it cleaner to set the variables.
	// Otherwise we would have to set each variable x y and z.

	m_vPosition = vPosition;					// Assign the position
	m_vView     = vView;						// Assign the view
	m_vUpVector = vUpVector;					// Assign the up vVector

	if ( STATE == ROTATING ) 
	{
		setRotationAndRadiusFromPosition();
	}
}


///////////////////////////////// ROTATE VIEW \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This rotates the view around the position
/////
///////////////////////////////// ROTATE VIEW \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void ACamera::RotateView(float X, float Y, float Z)
{
	CVector3 vVector;							// Vector for the position/view.

	// Get our view vVector (The direction we are facing)
	vVector.x = m_vView.x - m_vPosition.x;		// This gets the direction of the X	
	vVector.y = m_vView.y - m_vPosition.y;		// This gets the direction of the Y
	vVector.z = m_vView.z - m_vPosition.z;		// This gets the direction of the Z

	// If we pass in a negative X Y or Z, it will rotate the opposite way,
	// so we only need one function for a left and right , up or down rotation.
	// I suppose we could have one move function too, but I decided not too.

	if(X) {
		m_vView.z = (float)(m_vPosition.z + sin(X)*vVector.y + cos(X)*vVector.z);
		m_vView.y = (float)(m_vPosition.y + cos(X)*vVector.y - sin(X)*vVector.z);
	}
	if(Y) {
		m_vView.z = (float)(m_vPosition.z + sin(Y)*vVector.x + cos(Y)*vVector.z);
		m_vView.x = (float)(m_vPosition.x + cos(Y)*vVector.x - sin(Y)*vVector.z);
	}
	if(Z) {
		m_vView.x = (float)(m_vPosition.x + sin(Z)*vVector.y + cos(Z)*vVector.x);		
		m_vView.y = (float)(m_vPosition.y + cos(Z)*vVector.y - sin(Z)*vVector.x);
	}
}


///////////////////////////////// MOVE CAMERA BY MOUSE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This allows us to look around using the mouse, like in most first person games.
/////   
/////
///////////////////////////////// MOVE CAMERA BY MOUSE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void ACamera::MoveCameraByMouse(int mouseX, int mouseY)
{

	float deltaY  = 0.0f;							// This is the direction for looking up or down
	float rotateY = 0.0f;							// This will be the value we need to rotate around the Y axis (Left and Right)
	
	// Get the direction the mouse moved in, but bring the number down to a reasonable amount
	rotateY = (float) mouseX / 8000.0f;		
	deltaY  = (float) mouseY / 8000.0f;

	// Multiply the direction vVector for Y by an acceleration (The higher the faster is goes).
	m_vView.y += deltaY * 15;

	// Note, this is a bad way of doing this (Ideal would be spherical coordinates)

	// Check if the distance of our view exceeds 60 from our position, if so, stop it. (UP)
	if( ( m_vView.y - m_vPosition.y ) >  10)  m_vView.y = m_vPosition.y + 10;

	// Check if the distance of our view exceeds -60 from our position, if so, stop it. (DOWN)
	if( ( m_vView.y - m_vPosition.y ) < -10)  m_vView.y = m_vPosition.y - 10;

	// Here we rotate the view along the X avis depending on the direction (Left of Right)
	RotateView(0, -rotateY, 0);
}


///////////////////////////////// ROTATE AROUND POINT \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This rotates the camera position around a given point
/////
///////////////////////////////// ROTATE AROUND POINT \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void ACamera::RotateAroundPoint(CVector3 vCenter, float X, float Y, float Z)
{
	CVector3 vVector;							// Vector for the position/view.

	// Get the vVector from our position to the center we are rotating around
	vVector.x = m_vPosition.x - vCenter.x;		// This gets the direction of the X	
	vVector.y = m_vPosition.y - vCenter.y;		// This gets the direction of the Y
	vVector.z = m_vPosition.z - vCenter.z;		// This gets the direction of the Z

	// Rotate the position along the desired axis around the desired point vCenter
	if(X) {

		// Rotate the position up or down, then add it to the center point
		m_vPosition.z = (float)(vCenter.z + sin(X)*vVector.y + cos(X)*vVector.z);
		m_vPosition.y = (float)(vCenter.y + cos(X)*vVector.y - sin(X)*vVector.z);
	}
	if(Y) {
		// Rotate the position right or left, then add it to the center point
		m_vPosition.z = (float)(vCenter.z + sin(Y)*vVector.x + cos(Y)*vVector.z);
		m_vPosition.x = (float)(vCenter.x + cos(Y)*vVector.x - sin(Y)*vVector.z);
	}
	if(Z) {
		// Rotate the position diagnally right or diagnally down, then add it to the center point
		m_vPosition.x = (float)(vCenter.x + sin(Z)*vVector.y + cos(Z)*vVector.x);		
		m_vPosition.y = (float)(vCenter.y + cos(Z)*vVector.y - sin(Z)*vVector.x);
	}
}


/////// * /////////// * /////////// * NEW * /////// * /////////// * /////////// *

///////////////////////////////// STRAFE CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This strafes the camera left and right depending on the speed (-/+)
/////
///////////////////////////////// STRAFE CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void ACamera::StrafeCamera(float speed)
{
	// Strafing is quite simple if you understand what the cross product is.
	// If you have 2 vectors (say the up vVector and the view vVector) you can
	// use the cross product formula to get a vVector that is 90 degrees from the 2 vectors.
	// For a better explanation on how this works, check out the OpenGL "Normals" tutorial at our site.

	// Initialize a variable for the cross product result
	CVector3 vCross = {0};

	// Get the view vVector of our camera and store it in a local variable
	CVector3 vViewVector = {m_vView.x - m_vPosition.x, m_vView.y - m_vPosition.y, m_vView.z - m_vPosition.z};

	// Here we calculate the cross product of our up vVector and view vVector

	// The X value for the vVector is:  (V1.y * V2.z) - (V1.z * V2.y)													
	vCross.x = ((m_vUpVector.y * vViewVector.z) - (m_vUpVector.z * vViewVector.y));
														
	// The Y value for the vVector is:  (V1.z * V2.x) - (V1.x * V2.z)
	vCross.y = ((m_vUpVector.z * vViewVector.x) - (m_vUpVector.x * vViewVector.z));
														
	// The Z value for the vVector is:  (V1.x * V2.y) - (V1.y * V2.x)
	vCross.z = ((m_vUpVector.x * vViewVector.y) - (m_vUpVector.y * vViewVector.x));
	
	// Now we want to just add this new vVector to our position and view, as well as
	// multiply it by our speed factor.  If the speed is negative it will strafe the
	// opposite way.

	// Add the resultant vVector to our position
	m_vPosition.x += vCross.x * speed;
	m_vPosition.z += vCross.z * speed;

	// Add the resultant vVector to our view
	m_vView.x += vCross.x * speed;
	m_vView.z += vCross.z * speed;
}

/////// * /////////// * /////////// * NEW * /////// * /////////// * /////////// *


///////////////////////////////// MOVE CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This will move the camera forward or backward depending on the speed
/////
///////////////////////////////// MOVE CAMERA \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void ACamera::MoveCamera(float speed)
{
	CVector3 vVector={0};					// Init a vVector for our view

	// Get our view vVector (The direciton we are facing)
	vVector.x = m_vView.x - m_vPosition.x;		// This gets the direction of the X	
	vVector.y = m_vView.y - m_vPosition.y;		// This gets the direction of the Y
	vVector.z = m_vView.z - m_vPosition.z;		// This gets the direction of the Z

	m_vPosition.x += vVector.x * speed;		// Add our acceleration to our position's X
	m_vPosition.y += vVector.y * speed;		// Add our acceleration to our position's Y
	m_vPosition.z += vVector.z * speed;		// Add our acceleration to our position's Z

	m_vView.x += vVector.x * speed;			// Add our acceleration to our view's X
	m_vView.y += vVector.y * speed;			// Add our acceleration to our view's Y
	m_vView.z += vVector.z * speed;			// Add our acceleration to our view's Z
}


/*





For Spherical rotation around an object: 
Code: 

CamY = (Distance * scale) * sin(yRot * Pi / 180); 
temp = (Distance * scale) * cos(yRot * Pi / 180); 
CamX = temp * cos(xRot * Pi / 180); 
CamZ = temp * sin(xRot * Pi / 180); 
       
CamXat = 0; 
CamYat = 0; 
CamZat = 0; 
 


First what you need to do is calculate the Y distance, and then finding 
the hypotenuse of X and Z locations, you calculate them using that. 
the yRot is the vertical angle, and xRot is the horizontal angle 
(You should be changing these with the movements of the mouse, or with the keyboard). 
I would recommend stopping yRot from being bigger then 90 degrees and smaller then -90, 
because there's a bug in OpenGL which once you go over that mark, everything gets reversed, 
including your controls. Also, the CamXat, Y, and Z are just going to be the points you're 
looking at, say that the object is at location 0 ,0, 0. if you wanted to follow a moving 
object, then the code would look something like this. 

Code: 

CamY = ObjY + ((Distance * scale) * sin(yRot * Pi / 180)); 
temp = (Distance * scale) * cos(yRot * Pi / 180); 
CamX = ObjX + (temp * cos(xRot * Pi / 180)); 
CamZ = ObjZ + (temp * sin(xRot * Pi / 180)); 
       
CamXat = ObjX; 
CamYat = ObjY; 
CamZat = ObjZ;  








	function targetFromMouse() {


		oldMouseForce = currMouseForce;
		currMouseForce = 0;
		var tmpx = -this._xmouse;

		if (tmpx <= leftZoneStart) {
			tmpx += DEAD_ZONE_H;
			tmpx = tmpx*0.12;
			currMouseForce = tmpx;			
		} else if ( tmpx >= rightZoneStart) {
			tmpx -= DEAD_ZONE_H;
			tmpx = tmpx*0.12;
			currMouseForce = tmpx;			
		}		
		
		var tmpForce = ((currMouseForce+oldMouseForce)/2);
		
		if (xTarget <= slowDownLeftStart) {
			if (tmpForce < 0) {
				var tmp = 1-(slowDownLeftStart-xTarget)/SLOWDOWN_PADDING;
				//trace("Left: " add xTarget add "," add tmp)
				tmpForce *= tmp;
			}
		} else if (xTarget >= slowDownRightStart) {
			if (tmpForce > 0) {
				var tmp = 1+(slowDownRightStart-xTarget)/SLOWDOWN_PADDING;
				//trace("Right: " add xTarget add "," add tmp)
				tmpForce *= tmp;
			}
		}
		
		xTarget += tmpForce;
		
		if (xTarget < mainMinX) {
			xTarget = mainMinX;
		} else if (xTarget > mainMaxX) {
			xTarget = mainMaxX;
		}
	}
  */


/*
  void GLAPIENTRYgluLookAt(GLdouble eyex, 
	  GLdouble eyey, 
	  GLdouble eyez,	  
	  GLdouble centerx, 
	  GLdouble centery, 
	  GLdouble centerz,	  
	  GLdouble upx, 
	  GLdouble upy, 
	  GLdouble upz)
  {   
	  GLdouble m[16];   
	  GLdouble x[3], y[3], z[3];   
	  GLdouble mag;   
	  // Make rotation matrix    
	  
	  // Z vector   
	  z[0] = eyex - centerx;
	  z[1] = eyey - centery;
	  z[2] = eyez - centerz;
	  mag = sqrt(z[0] * z[0] + z[1] * z[1] + z[2] * z[2]);   
	  if (mag) {			
		  // mpichler, 19950515      
		  z[0] /= mag;      
		  z[1] /= mag;      
		  z[2] /= mag;   
		}   
	  //Y vector   
	  y[0] = upx;   
	  y[1] = upy;   
	  y[2] = upz;   
	  // X vector = Y cross Z    
	  x[0] = y[1] * z[2] - y[2] * z[1];   
	  x[1] = -y[0] * z[2] + y[2] * z[0];   
	  x[2] = y[0] * z[1] - y[1] * z[0];   
	  // Recompute Y = Z cross X   
	  y[0] = z[1] * x[2] - z[2] * x[1];   
	  y[1] = -z[0] * x[2] + z[2] * x[0];   
	  y[2] = z[0] * x[1] - z[1] * x[0];   
	  // mpichler, 19950515   
	  // cross product gives area of parallelogram, which is < 1.0 for    * non-perpendicular unit-length vectors; so normalize x, y here       
	  mag = sqrt(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);   
	  if (mag) {      
		  x[0] /= mag;      
		  x[1] /= mag;      
		  x[2] /= mag;   
	  }   
	  mag = sqrt(y[0] * y[0] + y[1] * y[1] + y[2] * y[2]);   
	  if (mag) {      
		  y[0] /= mag;      
		  y[1] /= mag;      
		  y[2] /= mag;   
	  }

	#define M(row,col)  m[col*4+row]   
	  M(0, 0) = x[0];   
	  M(0, 1) = x[1];   
	  M(0, 2) = x[2];   
	  M(0, 3) = 0.0;   
	  M(1, 0) = y[0];   
	  M(1, 1) = y[1];   
	  M(1, 2) = y[2];   
	  M(1, 3) = 0.0;   
	  M(2, 0) = z[0];   
	  M(2, 1) = z[1];   
	  M(2, 2) = z[2];   
	  M(2, 3) = 0.0;   
	  M(3, 0) = 0.0;   
	  M(3, 1) = 0.0;   
	  M(3, 2) = 0.0;   
	  M(3, 3) = 1.0;
    #undef M   

	  glMultMatrixd(m);   
	  // Translate Eye to Origin   
	  glTranslated(-eyex, -eyey, -eyez);}    
 
*/



