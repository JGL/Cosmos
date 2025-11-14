/*
*  AFboSurface.h
*  SDL OpenGL Template
*
*  Created by Andreas Muller on 15/11/2007.
*  Copyright 2007 Nanika. All rights reserved.
*
*/

#ifndef _A_FBO_SURFACE_H
#define _A_FBO_SURFACE_H

#include "ofConstants.h"

#include <iostream>
#include <vector>
#include <string>
using namespace std;

#include "../../Math/powerOfTwoFuncs.h"

#include "framebufferObject.h"
#include "renderBuffer.h"
#include "glErrorUtil.h"


class AFboSurface
{

public:

	AFboSurface();
	~AFboSurface();

	void init( int _desiredWidth, int _desiredHeight, bool _doPowerOfTwo );
	void init( int _desiredWidth, int _desiredHeight, bool _doPowerOfTwo, bool _needsDepth, GLenum _filtering );	

	void bindForDrawing();
	void bindForDrawing( bool clear );	
	void unBindForDrawing();

	void setDrawingResolution( int _w, int _h );	
	void setDrawingResolutionFrac( float _frac );
	
	void bindDrawUnbind( float _x, float _y, float _w, float _h );

	void setupScreen2D();
	void setupScreen2D( int _width, int _height );

	void setupScreen3D();	
	void setupScreen3D( float _fov, float _nearPlane, float _farPlane);

	void setViewPort( int _width, int _height );

	void setDesiredDepthBeforeInitalising( GLuint _depthMode );
	void setInternalFormatBeforeInitalising( GLuint _internalFormat );

	void setWrapMode( GLuint _wrapMode );

	int currentWidth, currentHeight;

	int desiredWidth, desiredHeight;
	float ratio;

	int textureWidth, textureHeight;
	float usedFracW, usedFracH;

	float currUsedFracW,  currUsedFracH;
	
	FramebufferObject*	fbo;
	GLuint				texID;
	Renderbuffer*		depthRenderBuffer;

	GLuint TEX_FBO_SQUARE_LIST;

	GLuint depthMode;
	GLuint wrapMode;
	GLuint internalFormat;

};

#endif