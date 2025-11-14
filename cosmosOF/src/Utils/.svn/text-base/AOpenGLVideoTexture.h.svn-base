
//AOpenGLVideoTexture.h

#ifndef __A_OPENGL_VIDEO_TEXTURE_H
#define __A_OPENGL_VIDEO_TEXTURE_H


#ifdef _WIN32
	#include <windows.h>    // included in all Windows apps
	#include <winuser.h>    // Windows constants
	#include <GL/gl.h>
	#include <GL/glu.h>
	//#include <Gl/glew.h>
#else	
	#include <OpenGL/gl.h>
	#include <OpenGL/glu.h>
#endif

#include "../Video/AVideoGrabberTypesAndEnums.h"
#include "../Math/powerOfTwoFuncs.h"

class AOpenGLVideoTexture
{

	public:

		AOpenGLVideoTexture();
		~AOpenGLVideoTexture();

		void initScreenDimensions( int _screenWidth, int _screenHeight );
		void initVideoDimensions( int _vidWidth, int _vidHeight );

		void updateFromImageData( unsigned char* _dat, int _imageWidth, int _imageHeight, int _vidFormat ); 
		
		void render();
		void render( int _w, int _h );

		GLuint videoTextureID;
		GLuint VIDEO_SQUARE_LIST;

		bool doPowerOfTwo;

		int screenWidth, screenHeight;
		int vidw, vidh;
		int texw, texh;
		float texUsedW, texUsedH;

		bool fullyInitialised;


	private:


};


#endif