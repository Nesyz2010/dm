repeat task.wait() until game:IsLoaded()
repeat task.wait() until game.Players and game.Players.LocalPlayer

local TweenService      = game:GetService("TweenService")
local Players           = game:GetService("Players")
local ReplicatedStorage = game:GetService("ReplicatedStorage")


local CommF = ReplicatedStorage:WaitForChild("Remotes"):WaitForChild("CommF_")


local function requestEntranceFirst()
    local entrancePos = Vector3.new(
        5661.5322265625,
        1013.0907592773438,
        -334.9649963378906
    )

    local ok, result = pcall(function()
        return CommF:InvokeServer("requestEntrance", entrancePos)
    end)

    if ok then
        warn("[requestEntrance] OK:", result)
    else
        warn("[requestEntrance] FAILED:", result)
    end
end


requestEntranceFirst()
task.wait(1.5) -- cho server xử lý xong teleport/entrance


local SPEED = 260
local targetPos = CFrame.new(5865.9482421875, 1208.5947265625, 872.6283569335938)

local function request()
    local args = {
        NPC = "Dojo Trainner",
        Command = "RequestQuest"
    }

    local ok, err = pcall(function()
        ReplicatedStorage
            :WaitForChild("Modules")
            :WaitForChild("Net")
            :WaitForChild("RF/InteractDragonQuest")
            :InvokeServer(args)
    end)

    if not ok then
        warn("[RequestQuest] Failed:", err)
    else
        warn("[RequestQuest] Sent remote successfully!")
    end
end

local function toposition(Pos, onDone)
    local plr  = Players.LocalPlayer
    local char = plr.Character or plr.CharacterAdded:Wait()
    local hrp  = char:WaitForChild("HumanoidRootPart")
    local hum  = char:FindFirstChildOfClass("Humanoid")

    local xTweenPosition = {}
    local root = char:FindFirstChild("Root")

    -- Create invisible Root part
    if not root then
        local K = Instance.new("Part")
        K.Size = Vector3.new(20, 0.5, 20)
        K.Name = "Root"
        K.Anchored = true
        K.Transparency = 1
        K.CanCollide = false
        K.CFrame = hrp.CFrame * CFrame.new(0, 0.6, 0)
        K.Parent = char
        root = K
    end

    local distance = (Pos.Position - hrp.Position).Magnitude
    local info = TweenInfo.new(distance / SPEED, Enum.EasingStyle.Linear)

    local function PartToPlayers()
        root.CFrame = hrp.CFrame
    end

    local function PlayersToPart()
        hrp.CFrame = root.CFrame
    end

    if hum and hum.Sit then hum.Sit = false end

    if distance <= 10 then
        root.CFrame = Pos
        hrp.CFrame = Pos
        if typeof(onDone) == "function" then onDone() end
        return xTweenPosition
    end

    local tweenObj = TweenService:Create(root, info, { CFrame = Pos })
    tweenObj:Play()

    function xTweenPosition:Stop()
        pcall(function()
            tweenObj:Cancel()
        end)
    end

    local running = true
    task.spawn(function()
        while running and tweenObj.PlaybackState == Enum.PlaybackState.Playing do
            task.wait()
            pcall(function()
                PlayersToPart()
                if (root.Position - hrp.Position).Magnitude >= 1 then
                    PartToPlayers()
                end
            end)
        end
    end)

    tweenObj.Completed:Connect(function()
        running = false
        pcall(function()
            hrp.CFrame = root.CFrame
        end)
        if typeof(onDone) == "function" then onDone() end
    end)

    return xTweenPosition
end


toposition(targetPos, function()
    task.wait(0.2)
    request()
end)
