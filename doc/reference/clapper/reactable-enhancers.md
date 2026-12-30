Title: Reactable Enhancers
Slug: reactable-enhancers

### Overview

[iface@Clapper.Reactable] is an interface to implement enhancers that react to the
playback and/or events that should influence it.

Such enhancer can work not only in a way that triggers external actions due to some
playback events, but also in reverse - alters playback or its queue due to some
external event. It can do so by getting a hold of the player that given enhancer
instance reacts to with [method@Clapper.Reactable.get_player].

For the basics about writing enhancers see [Clapper Enhancers](clapper-enhancers.html).

### Requirements

An enhancer of this type should implement any of the [iface@Clapper.Reactable] virtual
methods that it needs.

Note that when implementing [vfunc@Clapper.Reactable.queue_item_removed] you probably
also want to implement [vfunc@Clapper.Reactable.queue_cleared] as the former is not
called for each item when clearing the whole queue for performance reasons.

### Custom on-demand actions

In some cases an action needs to take place on user request (e.g. via keyboard shortcut).
The workflow of such implementation goes like this:

1. Enhancer notifies application about its extra action by sending it a custom `suggested-action`
   message. This can be done easily via [method@Clapper.Reactable.suggest_action]. Do this once
   for each action, usually in [vfunc@Clapper.Reactable.prepare].

2. Application listens for such messages by connecting to the player `message::suggested-action`
   signal and parses them. For GTK-based applications, `ClapperGtk` library provides a parsing
   function for convenience. As naming states, these are *suggestions*. Applications are
   free to ignore them and/or assign a different shortcut for them if suggested one is already used.

3. When user triggers an action, application uses [method@Clapper.Player.post_message] with
   recipient set to [enum@Clapper.PlayerMessageDestination.REACTABLES] and message structure
   name set to the action name read from `suggested-action`.

4. A reactable implements [vfunc@Clapper.Reactable.message_received] where it checks whether
   incoming message has name of an action it can handle (`gst_message_has_name (msg, action)`)
   and does its own logic then.
