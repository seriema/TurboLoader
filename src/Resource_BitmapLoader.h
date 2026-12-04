#ifndef A_RETRO_UI_BITMAPLOADER_H
#define A_RETRO_UI_BITMAPLOADER_H

#include <string>
#include <vector>

#include <stb_image.h>
#include <glm/vec2.hpp>

#include "platform.h"
#include "Resource_Handle.h"
#include "Resource_HandleManager.h"
#include "Resource_BitmapCollection.h"

namespace RetroResource
{
	class BitmapLoader
	{
		HandleManager    & _handle_manager;
		BitmapCollection & _bitmaps;

	public:
		BitmapLoader( HandleManager & handle_manager, BitmapCollection & bitmaps )
			: _handle_manager( handle_manager )
			, _bitmaps( bitmaps )
		{}

		u32 load( const std::string * names, const std::string * paths, Handle * handles, const u32 size = 1 )
		{
			u32 size0 = _bitmaps.handle.size();
			u32 size1 = size0;

			_bitmaps.handle.reserve( size );
			_bitmaps.name.reserve( size );
			_bitmaps.path.reserve( size );
			_bitmaps.size.reserve( size );
			_bitmaps.resource.reserve( size );

			for ( u32 i = 0; i < size; ++i )
			{
				const std::string & name = names[ i ].c_str();
				const std::string & path = paths[ i ].c_str();

				unsigned char * bitmap = nullptr; // RGBA, 4 bytes per pixel
				u32 w = 0, h = 0;

				// TODO Assert path is valid, otherwise handle error.

				load_image( path.c_str(), bitmap, w, h );
				// TODO Make sure no errors occured.

				Handle handle = _handle_manager.create();

				// TODO Make sure no name collision occurs!

				_bitmaps.handle_index.insert( { handle.id, size1 } );
				_bitmaps.name_index.insert( { name, size1 } );

				_bitmaps.handle.push_back( handle );
				_bitmaps.name.push_back( name );
				_bitmaps.path.push_back( path );
				_bitmaps.size.push_back( glm::vec2(w, h) );
				_bitmaps.resource.push_back( bitmap );

				handles[ size1 - size0 ] = handle;

				++size1;

				std::cout << "[bitmap loader] loaded: (" << handle.id << ") " << w << "x" << h << " '" << path << "'" << std::endl;
			}

			return size1 - size0;
		}

		void unload( Handle * handles, const u32 size = 1 )
		{
			u32 i_last = _bitmaps.handle.size() - 1;

			for ( u32 j = 0; j < size; ++j )
			{
				Handle handle = handles[ j ];
				u32 i = _bitmaps.handle_index.at( handle.id );

				std::string & name = _bitmaps.name[ i ];
				unsigned char * bitmap = static_cast< unsigned char* >( _bitmaps.resource[ i ] );

				Handle handle_last = _bitmaps.handle[ i_last ];
				std::string & name_last = _bitmaps.name[ i_last ];

				_bitmaps.handle_index[ handle_last.id ] = i;
				_bitmaps.name_index[ name_last ] = i;

				_bitmaps.handle_index.erase( handle.id );
				_bitmaps.name_index.erase( name );

				_bitmaps.handle[ i ] = _bitmaps.handle[ i_last ]; _bitmaps.handle.pop_back();
				_bitmaps.name[ i ] = _bitmaps.name[ i_last ]; _bitmaps.name.pop_back();
				_bitmaps.path[ i ] = _bitmaps.path[ i_last ]; _bitmaps.path.pop_back();
				_bitmaps.size[ i ] = _bitmaps.size[ i_last ]; _bitmaps.size.pop_back();
				_bitmaps.resource[ i ] = _bitmaps.resource[ i_last ]; _bitmaps.resource.pop_back();

				--i_last;

				_handle_manager.destroy( handle );
				stbi_image_free( bitmap );
			}
		}

	private:
		bool load_image( const char * path, unsigned char *& bitmap, u32 & w, u32 & h )
		{
			// OpenGL expects the first row at the bottom, stb_image gives the top row first.
			stbi_set_flip_vertically_on_load( 1 );

			int width = 0, height = 0, channels = 0;
			bitmap = stbi_load( path, &width, &height, &channels, 4 ); // force RGBA
			if ( bitmap == nullptr )
			{
				std::cout << "[bitmap loader] FAIL could not load '" << path << "': " << stbi_failure_reason() << std::endl;
				return false;
			}

			w = width;
			h = height;
			return true;
		}
	};
}

#endif //A_RETRO_UI_BITMAPLOADER_H
