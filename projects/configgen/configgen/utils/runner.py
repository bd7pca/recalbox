#!/usr/bin/env python

proc = None

# return code when demo mode ends upon user request
USERQUIT = 0x33
USERWANNAPLAY = 0x77

# Set a specific video mode
def runCommand(command, args, demoStartButtons, recalboxOptions, fixedScreenSize):
    global proc

    # Switch video mode if required
    from configgen.utils.architecture import Architecture
    arch = Architecture()
    chosenMode = 'default'
    if not fixedScreenSize and arch.isSupportingTvService:
        print("Calling tvservice")
        import configgen.utils.videoMode as videoMode
        chosenMode = videoMode.setVideoMode(command.videomode, command.delay)

    video_backend: str = args.videobackend
    if video_backend not in ["unknown", "default", "kms", "x11r7", "wayland", "dwl_cmd"]:
        video_backend = "default"
        print("Selected video backend: {}".format(video_backend))

    match video_backend:
        case "wayland":
            emulator_command: list = ["/usr/bin/dwl", "-s", " ".join('"{}"'.format(item) for item in command.array)]
        case _:
            emulator_command: list = command.array

    # Update environment
    import os
    command.env.update(os.environ)
    print("Running command: {}".format(" ".join(emulator_command)))

    if video_backend == "dwl_cmd":
        import time
        display = {'DISPLAY': ':0'}
        command.env.update(display)

        # Run dwl process
        dwl_cmd = ["/usr/bin/dwl"]
        try:
            import subprocess
            proc_dwl = subprocess.Popen(
                dwl_cmd,
                bufsize=-1,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                cwd=command.cwdPath
            )
        except Exception as e:
            print("Error running command!\nException: {}".format(e))

        time.sleep(1)

    # Run emulator process
    try:
        import subprocess
        proc = subprocess.Popen(
            emulator_command,
            bufsize=-1,
            env=command.env,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            cwd=command.cwdPath
        )
    except Exception as e:
        print("Error running command!\nException: {}".format(e))

    # Signal handling
    def signal_handler(_, __):
        print('Exiting')
        if proc:
            print('killing runner.proc')
            proc.kill()

    # Get signals
    import signal
    signal.signal(signal.SIGINT, signal_handler)

    # Run demo mode is required
    demo = None
    if args.demo:
        print("Running demo manager")
        from configgen import demoManager
        demo = demoManager.DemoManager(proc, args, demoStartButtons)

    exitcode = -1
    try:
        out, err = proc.communicate()
        exitcode = proc.returncode
        print("Process exitcode: {}".format(exitcode))
        if args.verbose:
            import sys
            sys.stderr.write("\x1b[33;20m↓↓↓ {} logs ↓↓↓\x1b[0m\n".format(command.array[0]))
            sys.stdout.write(out.decode('utf-8'))
            sys.stderr.write(err.decode('utf-8'))
            sys.stderr.write("\x1b[33;20m↑↑↑ end of {} logs ↑↑↑\n\x1b[0m".format(command.array[0]))
    except Exception as e:
        print("Emulator exited unexpectedly!\nException: {}".format(e))

    userQuit = False
    userWannaPlay = False
    if args.demo:
        userQuit = demo.userQuitted()
        userWannaPlay = demo.userWannaPlay()
        del demo

    if command.postExec is not None:
        command.postExec()

    if not fixedScreenSize:
        if chosenMode != 'default':
            import configgen.utils.videoMode as videoMode
            videoMode.setPrefered(recalboxOptions)

    if userQuit: return USERQUIT
    if userWannaPlay: return USERWANNAPLAY

    if video_backend == "dwl_cmd":
        os.system('killall dwl')

    return exitcode
