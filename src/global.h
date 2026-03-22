//
// Define optional globals here. LibSawwas utils will use the values here if not left NULL
//
#pragma once
#ifndef PGLOBALS_H
#define PGLOBALS_H
namespace pGlobals {

	int setCwdPtr();

	extern char* cwd_ptr; // Current Working Directory of processs module
	//extern char* now; // Current time point: 



}
#endif