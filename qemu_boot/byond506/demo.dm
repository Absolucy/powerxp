/world
	name = "PowerXP - Floppy Meadow"
	view = 5

/turf
	icon = 'demo.dmi'
	icon_state = "grass"

/turf/clover
	icon_state = "clover"

/turf/flowers
	icon_state = "flowers"

/turf/trail
	icon_state = "trail"

/turf/disk
	icon_state = "disk"

/mob
	icon = 'demo.dmi'
	icon_state = "player"

/mob/Login()
	loc = locate(6, 6, 1)
	. = ..()
	src << "Use the arrow keys to find the red floppy disk."
	src << "Start at ([x], [y])."

/mob/Move()
	. = ..()
	if(.)
		src << "Moved to ([x], [y])."
		if(istype(loc, /turf/disk))
			src << "Disk found! Walk back to the center to try again."
