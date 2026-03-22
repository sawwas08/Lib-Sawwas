#include "main.h"

///////# MACROS #/////// 
using std::this_thread::sleep_for;
using std::chrono::seconds;

///////# function declarations #///////
void error_callback(int error, const char* description);
void testfunct();
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

///////# main #/////// 
int main(int argc, char** argv)
{
	logger::LogW("Hello from sawwas src!");

	testfunct(); // TEST ANY STUFF WHEN RUNNING APP
	//Logger::setLogPtr("PotatoChipFR");
	logger::initFileLogger();

	if (!glfwInit()) // Ensure glfw is initialized by calling init statement and checking return
	{
		logger::LogErrorW("glfw failed to load brah");
		return 1; // Initialization failed
	}
	glfwSetErrorCallback(error_callback); // Define to glfw the error_callback defined after main()
	GLFWwindow* window = glfwCreateWindow(640, 480, "My Title", NULL, NULL); // Create first glfw window
	if (!window)
	{
		// Window or OpenGL context creation failed
		logger::LogErrorW("Window creation failed!!");
	}
	glfwSetKeyCallback(window, key_callback); // Set esc key callback
	glfwMakeContextCurrent(window); // Get context to use openGL in the window
	glfwSwapInterval(1); // Set buffer swap interval to 1 (idk wgat tat means)
	while (!glfwWindowShouldClose(window)) // properly handle closing window, code body runs while window is active
	{
		// Keep running
		glfwPollEvents();
	}
	//sleep_for(seconds(10)); // Wait 10 secs to terminate glfw window
	glfwDestroyWindow(window);


	glfwTerminate();

	return 0;
}

///////# CALLBACKS: #///////
void error_callback(int error, const char* description) { fprintf(stderr, "Error: %s\n", description); }

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {	
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GLFW_TRUE);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void testfunct() {
	logger::LogW("yo from testfunct");
	ll::link<int>* head = ll::createLink(1);
	ll::pushBack(head, 4);
	ll::push(head, 4);
	ll::printList(head, 0);
	const char* foo = "yoooo";
	const char* bar = "whatsup";
	const char* baz = "hallo";

	ll::link<const char*>* strhead = ll::createLink<const char*>(foo);
	ll::pushBack(strhead, baz);
	ll::pushBack(strhead, bar);
	ll::printList(strhead, 1);
	std::cout << ll::memberCount(strhead) << std::endl;
	ll::freeList(strhead);
	ll::printList(strhead, 0);
}
