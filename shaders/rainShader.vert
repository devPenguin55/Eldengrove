#version 330 compatibility

layout(location = 0) in vec4 rainData;
layout(location = 1) in float endpoint;

uniform vec3 playerPosition;
uniform vec2 windVelocity;
uniform float time;
uniform int playerUnderCeiling;

out float rainAlpha;

void main() {
    vec3 offset = rainData.xyz;
    float seed = rainData.w;

    float fallSpeed = 22.0 + seed * 12.0;
    float fallDistance = mod(time * fallSpeed / 35.0 + seed, 1.0) * 35.0;

    vec3 position = playerPosition + offset;

    position.y += 20.0 - fallDistance;

    float elapsedFall = fallDistance / fallSpeed;

    position.x += windVelocity.x * elapsedFall;
    position.z += windVelocity.y * elapsedFall;

    float streakLength = 0.65;
    position.x -= endpoint * windVelocity.x / fallSpeed * streakLength;
    position.z -= endpoint * windVelocity.y / fallSpeed * streakLength;
    position.y -= endpoint * streakLength * 1.5;

    position.x = playerPosition.x + mod(position.x - playerPosition.x + 35.0, 70.0) - 35.0;
    position.z = playerPosition.z + mod(position.z - playerPosition.z + 35.0, 70.0) - 35.0;

    rainAlpha = 0.15 + seed * 0.25;


    if (playerUnderCeiling == 1) {
        if (((playerPosition.x - position.x)*(playerPosition.x - position.x) + (playerPosition.z - position.z)*(playerPosition.z - position.z))
            < 8.0) {
                rainAlpha = 0.0;
            }
    }

    if (playerUnderCeiling == 2) {
        rainAlpha = 0.0;
    }

    gl_Position = gl_ModelViewProjectionMatrix * vec4(position, 1.0);
}
