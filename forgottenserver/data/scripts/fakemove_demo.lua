local fakeMove = TalkAction("/fakemove")

local fakeMoveOptions = {
	jump = {
		x = -64,
		y = -64,
		startDuration = 200,
		holdDuration = 20,
		endDuration = 200,
		xStartEquation = "outQuad",
		yStartEquation = "outQuad",
		xEndEquation = "inQuad",
		yEndEquation = "inQuad",
		keepOnTop = true
	},

	balljump = {
		x = -96,
		y = -96,
		startDuration = 500,
		holdDuration = 80,
		endDuration = 1200,
		xStartEquation = "inQuad",
		yStartEquation = "inQuad",
		xEndEquation = "outBounce",
		yEndEquation = "outBounce",
		keepOnTop = true
	},

	levitation = {
		x = -48,
		y = -48,
		startDuration = 900,
		holdDuration = 2000,
		endDuration = 900,
		xStartEquation = "inOutSine",
		yStartEquation = "inOutSine",
		xEndEquation = "inOutSine",
		yEndEquation = "inOutSine",
		keepOnTop = true
	},

	knockback = {
		x = 6,
		y = 0,
		startDuration = 120,
		holdDuration = 20,
		endDuration = 170,
		xStartEquation = "outCubic",
		yStartEquation = "outCubic",
		xEndEquation = "outQuad",
		yEndEquation = "outQuad",
		keepOnTop = false
	},
	
	cancellation = {
		x = 100,
		y = -80,
		startDuration = 1500,
		holdDuration = 2000,
		endDuration = 1000,
		xStartEquation = "outElastic",
		yStartEquation = "outElastic",
		xEndEquation = "outCubic",
		yEndEquation = "outBounce",
		keepOnTop = true
	},

	replacement = {
		x = 100,
		y = -70,
		startDuration = 1200,
		holdDuration = 1000,
		endDuration = 800,
		xStartEquation = "outQuad",
		yStartEquation = "outQuad",
		xEndEquation = "inQuad",
		yEndEquation = "outBounce",
		keepOnTop = true
	},

	recoil = {
		x = -24,
		y = 6,
		startDuration = 60,
		holdDuration = 0,
		endDuration = 420,
		xStartEquation = "outExpo",
		yStartEquation = "outExpo",
		xEndEquation = "outElastic",
		yEndEquation = "outElastic",
		keepOnTop = false
	},

	stunned = {
		x = 20,
		y = -4,
		startDuration = 650,
		holdDuration = 0,
		endDuration = 650,
		xStartEquation = "outElastic",
		yStartEquation = "outElastic",
		xEndEquation = "outElastic",
		yEndEquation = "outElastic",
		keepOnTop = false
	},

}

local function setKnockbackDirection(player, config)
	local spectators = Game.getSpectators(player:getPosition(), false, true, 1, 1, 1, 1)
	local target = nil

	for _, spectator in ipairs(spectators) do
		if spectator:getId() ~= player:getId() then
			if target then return false end

			target = spectator
		end
	end

	if not target then
		return false
	end

	local pos = player:getPosition()
	local targetPos = target:getPosition()

	local dx = 0
	if pos.x > targetPos.x then
		dx = 1
	elseif pos.x < targetPos.x then
		dx = -1
	end

	local dy = 0
	if pos.y > targetPos.y then
		dy = 1
	elseif pos.y < targetPos.y then
		dy = -1
	end

	config.x = 6 * dx
	config.y = 6 * dy

	return true
end

function fakeMove.onSay(player, words, param)
	param = param:lower()

	if param == "cancel" then
		player:cancelFakeMove()
		return false
	end

	local moveConfig = fakeMoveOptions[param]
	if not moveConfig then
		return false
	end

	if (param == "knockback" or param == "recoil" or param == "stunned") and not setKnockbackDirection(player, moveConfig) then
		return false
	end

	player:fakeMove(moveConfig)

	if param == "cancellation" then
		addEvent(function(playerId)
			local p = Player(playerId)

			if p then
				p:sendTextMessage(MESSAGE_EVENT_ADVANCE, "replacing fakemove...")
				p:cancelFakeMove()
			end
		end, 500, player:getId())
		
	elseif param == "replacement" then
		addEvent(function(playerId)
			local p = Player(playerId)

			if p then
				p:sendTextMessage(MESSAGE_EVENT_ADVANCE, "switch fakemove...")
				p:fakeMove({
					x = -80,
					y = -30,
					startDuration = 500,
					holdDuration = 0,
					endDuration = 500,
					xStartEquation = "outBack",
					yStartEquation = "outSine",
					xEndEquation = "inOutSine",
					yEndEquation = "outBounce",
					keepOnTop = false
				})
			end
		end, 400, player:getId())
	end
	return false
end

fakeMove:separator(" ")
fakeMove:register()
