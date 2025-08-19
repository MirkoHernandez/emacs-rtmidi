(require 'ert)

(load-library "build/emacs-rtmidi")
(require 'rtmidi)

(ert-deftest rtmidi-test-send-message ()
  (let ((rtmidi-instance  (rtmidi-create-output-instance)))
    (should-not (equal rtmidi-instance nil))
    (rtmidi-send-message rtmidi-instance #xc0 26 nil)
    ;; note on
    (rtmidi-send-message rtmidi-instance #x90 71 127 )
    (rtmidi-send-message rtmidi-instance #x90 72 100 )
    (rtmidi-send-message rtmidi-instance #x90 73 100 )
    (sleep-for 2)
    ;; note off
    (rtmidi-send-message rtmidi-instance #x80 71 127 )
    (rtmidi-send-message rtmidi-instance #x80 72 100 )
    (rtmidi-send-message rtmidi-instance #x80 73 100 )
   ;; change instrument 
    (rtmidi-send-message rtmidi-instance #xc0 40 nil)
    ;; note on
    (rtmidi-send-message rtmidi-instance #x90 71 127 )
    (rtmidi-send-message rtmidi-instance #x90 72 100 )
    (rtmidi-send-message rtmidi-instance #x90 73 100 )
    (sleep-for 2)
    ;; note off
    (rtmidi-send-message rtmidi-instance #x80 71 127 )
    (rtmidi-send-message rtmidi-instance #x80 72 100 )
    (rtmidi-send-message rtmidi-instance #x80 73 100 )
    (rtmidi-delete-output-instance rtmidi-instance)))

(ert-deftest rtmidi-test-get-message ()
  (let ((rtmidi-instance  (rtmidi-create-input-instance))
	(rtmidi-output-instance  (rtmidi-create-output-instance)))
    (should-not (equal rtmidi-instance nil))
    (should-not (equal rtmidi-output-instance nil))
    ;; TODO: find a way to test the incoming message.
    (rtmidi-send-message rtmidi-output-instance #x90 72 100)
    (should (equal (rtmidi-get-message rtmidi-instance) nil))

    (rtmidi-delete-input-instance rtmidi-instance)
    (rtmidi-delete-output-instance rtmidi-output-instance)))
