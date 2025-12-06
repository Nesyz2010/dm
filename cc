repeat task.wait() until game:IsLoaded()
repeat task.wait() until game.Players and game.Players.LocalPlayer

local TweenService = game:GetService("TweenService")
local Players = game:GetService("Players")

local SPEED = 260

-- Vị trí cần di chuyển tới
local targetPos = CFrame.new(-233.90501403808594, 20.924442291259766, 5566.68603515625)


-- HÀM DI CHUYỂN (TWEEN)

local function toposition(Pos)
    local plr = Players.LocalPlayer
    local char = plr.Character or plr.CharacterAdded:Wait()
    local hrp = char:WaitForChild("HumanoidRootPart")
    local hum = char:FindFirstChildOfClass("Humanoid")

    local xTweenPosition = {}
    local root = char:FindFirstChild("Root")

    -- Tạo Part "Root" vô hình để tween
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

    if hum and hum.Sit then
        hum.Sit = false
    end

    -- Nếu khoảng cách quá gần thì dịch chuyển thẳng luôn
    if distance <= 10 then
        root.CFrame = Pos
        hrp.CFrame = Pos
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
    end)

    return xTweenPosition
end

--DI CHUYỂN
toposition(targetPos)
