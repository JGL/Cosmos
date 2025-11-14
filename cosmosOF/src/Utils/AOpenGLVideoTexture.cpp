
#include "AOpenGLVideoTexture.h"



AOpenGLVideoTexture::AOpenGLVideoTexture()
{

	fullyInitialised = false;
	doPowerOfTwo = true;

}


AOpenGLVideoTexture::~AOpenGLVideoTexture()
{

}



void AOpenGLVideoTexture::initScreenDimensions( int _screenWidth, int _screenHeight )
{
	screenWidth		= _screenWidth;
	screenHeight	= _screenHeight;
}

void AOpenGLVideoTexture::initVideoDimensions( int _vidWidth, int _vidHeight )
{
	if( fullyInitialised ) return;

	vidw = _vidWidth;
	vidh = _vidHeight;

	if( doPowerOfTwo )
	{

		texw = ceilPowerOf2( max( vidw, vidh ) );
		texh = texw;

		texUsedW = (float) vidw / (float) texw;
		texUsedH = (float) vidh / (float) texh;
	}
	else
	{
		texw = vidw;
		texh = vidh;
		texUsedW = 1.0f;
		texUsedH = 1.0f;
	}

	// create the display list we'll use to draw frames
	VIDEO_SQUARE_LIST = glGenLists(1);
	glNewList(VIDEO_SQUARE_LIST, GL_COMPILE);
		glBegin( GL_QUADS );
		/*
			glTexCoord2f(0.0f, texUsedH);		glVertex2f( 0.0f, 1.0f );
			glTexCoord2f(0.0f, 0.0f);			glVertex2f( 0.0f, 0.0f );
			glTexCoord2f(texUsedW, 0.0f);		glVertex2f( 1.0f, 0.0f );
			glTexCoord2f(texUsedW, texUsedH);	glVertex2f( 1.0f, 1.0f );
		*/
			glTexCoord2f(0.0f, texUsedH);		glVertex2i( 0, screenHeight );
			glTexCoord2f(0.0f, 0.0f);			glVertex2i( 0, 0 );
			glTexCoord2f(texUsedW, 0.0f);		glVertex2i( screenWidth, 0 );
			glTexCoord2f(texUsedW, texUsedH);	glVertex2i( screenWidth, screenHeight );

		glEnd();
	glEndList();

	// create the video texture
	glEnable(GL_TEXTURE_2D);
	glGenTextures( 1, &videoTextureID );

	glBindTexture(GL_TEXTURE_2D, videoTextureID);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);	// Set Texture Max Filter
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);	// Set Texture Min Filter
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texw, texh, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, NULL );		
	glDisable(GL_TEXTURE_2D);

	fullyInitialised = true;
}



void AOpenGLVideoTexture::updateFromImageData( unsigned char* _dat, int _imageWidth, int _imageHeight, int _vidFormat )
{
	// update the video texture
	glEnable(GL_TEXTURE_2D);								
	glBindTexture(GL_TEXTURE_2D, videoTextureID );

	if ( _vidFormat == VID_FORMAT_BGR )
	{
		glTexSubImage2D (GL_TEXTURE_2D, 0, 0, 0, _imageWidth, _imageHeight, GL_BGR_EXT, GL_UNSIGNED_BYTE, _dat );
	}

	if ( _vidFormat == VID_FORMAT_RGB )
	{
		glTexSubImage2D (GL_TEXTURE_2D, 0, 0, 0, _imageWidth, _imageHeight, GL_RGB, GL_UNSIGNED_BYTE, _dat );
	}
	else if ( _vidFormat == VID_FORMAT_GREYSCALE || _vidFormat == VID_FORMAT_Y8 )
	{
		glTexSubImage2D (GL_TEXTURE_2D, 0, 0, 0, _imageWidth, _imageHeight, GL_LUMINANCE, GL_UNSIGNED_BYTE, _dat );	
	}

	glDisable(GL_TEXTURE_2D);
}

void AOpenGLVideoTexture::render()
{
	render( screenWidth, screenHeight );
}

void AOpenGLVideoTexture::render( int _w, int _h )
{
	glColor3f( 1.0f, 1.0f, 1.0f );
	glEnable( GL_TEXTURE_2D );
	glBindTexture( GL_TEXTURE_2D, videoTextureID );
	//	glCallList( videoTexture.VIDEO_SQUARE_LIST );

		glBegin( GL_QUADS );
			glTexCoord2f(0.0f, texUsedH);		glVertex2i( 0, _h );
			glTexCoord2f(0.0f, 0.0f);			glVertex2i( 0, 0 );
			glTexCoord2f( texUsedW, 0.0f);		glVertex2i( _w, 0 );
			glTexCoord2f( texUsedW, texUsedH);	glVertex2i( _w, _h );
		glEnd();

	glDisable( GL_TEXTURE_2D );
}

/*
int screenWidth, screenHeight;
int vidw, vidh;
int texw, texh;
float texUsedW, texUsedH;

*/