# Emacs RtMidi

Emacs lisp bindings for the RtMidi library. 

# Requirements for building

- C++ compiler.
- the RtMidi library.

# Building

Clone the repository and then build.

```console
make
```

# Configuration

Add emacs-rtmidi.so's directory to the load-path. Then the package can be
loaded.

```emacs-lisp
(add-to-list 'load-path <rtmidi-dir>)
(require 'rtmidi)
```

# Documentation 

### rtmidi-create-input-instance

Create and return an RtMidi input instance.

### rtmidi-create-output-instance

Create and return an RtMidi output instance.

### rtmidi-delete-input-instance

Delete the RtMidi input instance provided as an argument

### rtmidi-delete-output-instance

Delete the RtMidi output instance provided as an argument

### rtmidi-get-message

Return a received midi message (represented as a vector of three values) or nil.
The only argument must be an RtMidi input instance.

### rtmidi-send-message

Send a midi message, the first argument must be an RtMidi output
instance, the other three arguments are the three bytes used in the
midi message, when the last argument is nil, only a two byte message
is send.

# Sample

The following examples were tested using FluidSynth and VMPK.

```console
fluidsynth -a alsa -m alsa_seq -o midi.autoconnect=1 /usr/share/sounds/sf3/default-GM.sf3
```

Reading messages (this will block Emacs, C-g can be used to exit the loop).

```emacs-lisp
(defun rtmidi-read-messages ()
  (interactive) 
  (let ((rtmidi-instance  (rtmidi-create-input-instance)))
    (while t
      (when-let ((midi-message (rtmidi-get-message rtmidi-instance)))
	(message "midi message:%s" midi-message)
	(sleep-for 0.01)))
    (rtmidi-delete-input-instance rtmidi-instance)))
```

Sending messages, this example plays a note for a few seconds, then
changes the instrument and then plays the same note.

```emacs-lisp
  (let ((rtmidi-instance  (rtmidi-create-output-instance)))
    ;; note on
    (rtmidi-send-message rtmidi-instance #x90 71 127 )
    (sleep-for 4)
    ;; note off
    (rtmidi-send-message rtmidi-instance #x80 71 127 )
	
    ;; change the instrument
    (rtmidi-send-message rtmidi-instance #xc0 40 nil)
    
    ;; note on
    (rtmidi-send-message rtmidi-instance #x90 71 127 )
    (sleep-for 4)
    ;; note off
    (rtmidi-send-message rtmidi-instance #x80 71 127 )
	(rtmidi-delete-output-instance rtmidi-instance)
	)
```
