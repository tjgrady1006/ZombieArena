#include "TextureHolder.h"

// Include the "Assert Feature"
#include <assert.h>

TextureHolder* TextureHolder::m_s_Instance = nullptr;

TextureHolder::TextureHolder() 
{
	assert(m_s_Instance == nullptr);
	m_s_Instance = this;
}

Texture& TextureHolder::GetTexture(string const& filename) 
{
	// Get a reference to m_Texture using m_s_Instance
	auto& m = m_s_Instance->m_Textures;		// Auto = map<string, Texture>

	// Create an iterator to hold a key-value-pair (kvp)
	// and search for the required kvp using the passed in filename
	auto keyValuePair = m.find(filename);		// Auto = map<string, Texture>::iterator

	// Is there a match?
	if (keyValuePair != m.end()) 
	{
		// Yes, return the texture, the second part of the kvp, the texture
		return keyValuePair->second;
	}
	else 
	{
		// If the file name is not found
		// Create a new kvp using the filename
		auto& texture = m[filename];
		// Load the texture from the file in the usual way
		texture.loadFromFile(filename);
		// Return the texture to the calling code
		return texture;
	}
}