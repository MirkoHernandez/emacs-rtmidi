#include <stdio.h>
#include <vector>
#include <rtmidi/RtMidi.h>
#include <unistd.h>
#include <string.h>

#include "emacs-module.h"

int plugin_is_GPL_compatible;
static void null_finalizer (void *ptr) noexcept {}

void
elisp_write_message(emacs_env *env, const char *message, char send_stderr)
{
	emacs_value message_fn = env->intern(env, "message");
	emacs_value elisp_string = env->make_string(env, message, strlen(message));
  
	emacs_value args[] = {elisp_string};
	env->funcall(env, message_fn, 1, args);
	if (send_stderr)
		std::cerr << message << std::endl;
}

extern "C" emacs_value
EmacsRtMidiCreateInputInstance (emacs_env *env, ptrdiff_t nargs, emacs_value args[],
				void *data) noexcept
{
	try {
		RtMidiIn *midiIn = new RtMidiIn();
    
		if (midiIn->getPortCount() == 0) {
			elisp_write_message(env,"No input MIDI ports available.", false);
			return env->intern (env, "nil");
		}
		midiIn->openPort(0);
		return env->make_user_ptr (env, null_finalizer, midiIn);
	} catch (const RtMidiError& error) {
		elisp_write_message(env,"Error creating input instance.", true);
		return env->intern (env, "nil");
	}
}

extern "C" emacs_value
EmacsRtMidiCreateOutputInstance (emacs_env *env, ptrdiff_t nargs, emacs_value args[],
				 void *data) noexcept
{
	try {
		RtMidiOut *midiOut = new RtMidiOut();
    
		if (midiOut->getPortCount() == 0) {
			elisp_write_message(env,"No output MIDI ports available.", true);
			return env->intern (env, "nil");
		}
		midiOut->openPort(0);
		return env->make_user_ptr (env, null_finalizer, midiOut);
	} catch (const RtMidiError& error) {
		elisp_write_message(env,"Error creating output RtMidi instance.", true);
		return env->intern (env, "nil");
	}
}

extern "C" emacs_value
EmacsRtMidiGetMessage (emacs_env *env, ptrdiff_t nargs, emacs_value args[],
		       void *data) noexcept {
  
	RtMidiIn *midiIn = (RtMidiIn*) env->get_user_ptr (env, args[0]);
	if (midiIn == NULL)
		return env->intern (env, "nil");
  
	std::vector<unsigned char> message;
	midiIn->getMessage(&message);
	if (!message.empty()) {
		emacs_value status  = env->make_integer(env, message[0]);
		emacs_value data  = env->make_integer(env, message[1]);
		emacs_value data2  = env->make_integer(env, message[2]);
		emacs_value elements[] = { status, data, data2};
		emacs_value vector_fn = env->intern(env, "vector");
		return env->funcall (env,vector_fn, 3, elements);
	}
	return env->intern (env, "nil");
}

extern "C" emacs_value
EmacsRtMidiSendMessage (emacs_env *env, ptrdiff_t nargs, emacs_value args[],
			void *data) noexcept {
	
	RtMidiOut *midiOut = (RtMidiOut*) env->get_user_ptr (env, args[0]);
	if (midiOut == NULL)
		return env->intern (env, "nil");

	int status = env->extract_integer(env,args[1]);
	int note = env->extract_integer(env,args[2]);
	int velocity;
	if (env->is_not_nil(env,args[3]))
		velocity = env->extract_integer(env,args[3]);
		
	std::vector<unsigned char> message;
	message.push_back(status);
	message.push_back(note);
	if (env->is_not_nil(env,args[3]))
		message.push_back(velocity);
	midiOut->sendMessage(&message);
	  
	return env->intern (env, "t");
}

extern "C" emacs_value
EmacsRtMidiDeleteInputInstance (emacs_env *env, ptrdiff_t nargs, emacs_value args[],
				void *data) noexcept {
	RtMidiIn *midiIn = (RtMidiIn*) env->get_user_ptr (env, args[0]);
	if (midiIn == NULL)
		return env->intern (env, "nil");
	midiIn->closePort();
	delete midiIn;
	return env->intern (env, "t");
}

extern "C" emacs_value
EmacsRtMidiDeleteOutputInstance (emacs_env *env, ptrdiff_t nargs, emacs_value args[],
				 void *data) noexcept {
	RtMidiOut *midiOut = (RtMidiOut*) env->get_user_ptr (env, args[0]);
	if (midiOut == NULL)
		return env->intern (env, "nil");
	midiOut->closePort();
	delete midiOut;
	return env->intern (env, "t");
}

//// Emacs module initialization code

/* Lisp utilities for easier readability (simple wrappers).  */

/* Provide FEATURE to Emacs.  */
static void
provide (emacs_env *env, const char *feature)
{
	emacs_value Qfeat = env->intern (env, feature);
	emacs_value Qprovide = env->intern (env, "provide");
	emacs_value args[] = { Qfeat };

	env->funcall (env, Qprovide, 1, args);
}

/* Bind NAME to FUN.  */
static void
bind_function (emacs_env *env, const char *name, emacs_value Sfun)
{
	emacs_value Qfset = env->intern (env, "fset");
	emacs_value Qsym = env->intern (env, name);
	emacs_value args[] = { Qsym, Sfun };

	env->funcall (env, Qfset, 2, args);
}


/* Module init function.  */
int
emacs_module_init (emacs_runtime *ert) noexcept
{
  
	if (ert->size < sizeof (*ert))
		return 1;
  
	emacs_env *env = ert->get_environment (ert);
  
	if (env->size < sizeof (*env))
		return 2;
  
#define DEFUN(lsym, csym, amin, amax, doc, data)			\
	bind_function (env, lsym,					\
		       env->make_function (env, amin, amax, csym, doc, data))

	DEFUN ("rtmidi-create-input-instance", EmacsRtMidiCreateInputInstance, 0, 0, "Create an RtMidi input instance.", NULL);
	DEFUN ("rtmidi-create-output-instance", EmacsRtMidiCreateOutputInstance, 0, 0, "Create an RtMidi output instance.", NULL);
	DEFUN ("rtmidi-get-message", EmacsRtMidiGetMessage, 1, 1, "Receive a midi message using an RtMidi input instance.", NULL);
	DEFUN ("rtmidi-send-message", EmacsRtMidiSendMessage, 4, 4, "Sends midi message using an RtMidi output instance.", NULL);
	DEFUN ("rtmidi-delete-input-instance", EmacsRtMidiDeleteInputInstance, 1, 1, NULL, NULL);
	DEFUN ("rtmidi-delete-output-instance", EmacsRtMidiDeleteOutputInstance, 1, 1, NULL, NULL);
#undef DEFUN

	provide (env, "rtmidi");
	return 0;
}
