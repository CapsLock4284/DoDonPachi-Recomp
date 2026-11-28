/* macOS implementation of the Cave68kSDK port kit's paths API. BSD-3-Clause. */
#include "paths.h"

#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

const char *paths_folder(void)
{
	static char *folder;

	if (!folder)
	{
		folder = SDL_GetPrefPath("", CAVE_PORT_FOLDER);
		if (!folder || access(folder, W_OK | X_OK) != 0)
		{
			fprintf(stderr, "Cannot open the game's data folder (%s): %s\n",
				folder ? folder : "Application Support/" CAVE_PORT_FOLDER,
				folder ? "the folder is not writable" : SDL_GetError());
			exit(EXIT_FAILURE);
		}
	}
	return folder;
}

static bool find_in(const char *folder, const char *path, char *out, size_t size)
{
	const int length = snprintf(out, size, "%s%s", folder, path);

	return length >= 0 && (size_t)length < size && access(out, F_OK) == 0;
}

void paths_find(const char *path, char *out, size_t size)
{
	if (path[0] && path[0] != '/' && access(path, F_OK) != 0)
	{
		if (find_in(paths_folder(), path, out, size))
			return;
		char *const base = SDL_GetBasePath();    /* Contents/Resources in an app bundle */
		const bool found = base && find_in(base, path, out, size);

		SDL_free(base);
		if (found)
			return;
	}
	snprintf(out, size, "%s", path);
}
