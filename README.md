# libstardos

libstardos is an effort to supply some utilities for working with STARDOS in C++
and Python.

## Python

A generic heartbeat publisher is currently written. Use `from libstardos import
StardosNode` to import the base class, then extend `StardosNode`. A timer is also
created by default to publish heartbeat messages. Modify `self.heartbeat_message`
to change the state that is reported to StarCommand.
